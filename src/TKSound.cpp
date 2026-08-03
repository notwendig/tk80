/*
 * TKSound.cpp
 *
 *  Created on: 18.04.2014
 *      Author: juergen
 */

#include "TKSound.h"
// Andrew Greensted - Feb 2010
// http://www.labbookpages.co.uk
// Version 1

#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <pthread.h>

#include <QTemporaryFile>
#include <QFile>
#include <QDebug>

class QTResSndFile : public QFile
{
public:
   QTResSndFile(const QString & resName)
     :QFile(resName)
   {
   }
   operator SF_VIRTUAL_IO* () { return &QTResSndFile::iob;}
protected:
   static sf_count_t  my_get_filelen(void *user_data);
   static sf_count_t  my_seek(sf_count_t offset, int whence, void *user_data);
   static sf_count_t  my_read(void *ptr, sf_count_t count, void *user_data);
   static sf_count_t  my_write(const void *ptr, sf_count_t count, void *user_data);
   static sf_count_t  my_tell(void *user_data);
   static SF_VIRTUAL_IO iob;
};

SF_VIRTUAL_IO QTResSndFile::iob = {
QTResSndFile::my_get_filelen,
QTResSndFile::my_seek,
QTResSndFile::my_read,
QTResSndFile::my_write,
QTResSndFile::my_tell
};

sf_count_t  QTResSndFile::my_get_filelen(void *user_data)
{
  QFile* f = (QFile*) user_data;
  return f->size();
}

sf_count_t  QTResSndFile::my_seek(sf_count_t offset, int whence, void *user_data)
{
  QFile* f = (QFile*) user_data;
  switch(whence)
  {
    case SEEK_CUR: return f->seek(f->pos()+offset);break;
    case SEEK_SET: return f->seek(offset); break;
    case SEEK_END: return f->seek(f->size() - offset);break;
  }
  return -1;
}

sf_count_t  QTResSndFile::my_read(void *ptr, sf_count_t count, void *user_data)
{
  QFile* f = (QFile*) user_data;
  return f->read((char*)ptr,count);
}

sf_count_t  QTResSndFile::my_write(const void *ptr, sf_count_t count, void *user_data)
{
  QFile* f = (QFile*) user_data;
  return f->write((char*)ptr,count);
}

sf_count_t  QTResSndFile::my_tell(void *user_data)
{
  QFile* f = (QFile*) user_data;
  return f->pos();
}

TKSound::TKSound()
:m_buffer(0)
,m_sthread(0)
{
	init();

	m_default_driver = ao_default_driver_id();

}

TKSound::~TKSound() {
	/* -- Close and shutdown -- */

	ao_shutdown();
	if(m_buffer)
		delete [] m_buffer;
}


/* -- Play some stuff -- */
void *TKSound::sndthread(void* tks)
{
	TKSound *ptks = (TKSound*) tks;

	pthread_setcancelstate(PTHREAD_CANCEL_ENABLE,0);
	pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS,0);

	ao_device *device = ao_open_live(ptks->m_default_driver, &ptks->m_format, NULL /* no options */);
	if (device != NULL)
	{
		ao_play(device, (char*) ptks->m_buffer,  ptks->m_sndInfo.frames * sizeof(short));
		ao_close(device);
	}
	ptks->m_sthread = 0;
	pthread_exit(0);
}


void TKSound::play(void)
{
	if(m_sthread)
	{
		pthread_cancel(m_sthread);
		pthread_join(m_sthread,0);
		m_sthread = 0;
	}
	pthread_create(&m_sthread, 0, sndthread, this);

}

void TKSound::load(const QString &filename)
{
	if(m_sthread)
	{
		pthread_cancel(m_sthread);
		pthread_join(m_sthread,0);
		m_sthread = 0;
	}

	if(m_buffer)
	{
		delete [] m_buffer;
		m_buffer = 0;
	}

	// Open sound file
	SNDFILE *sndFile = 0;
	QTResSndFile resf(filename);

	if(!resf.open(QIODevice::ReadOnly))
	{
		qDebug() << "F:" << resf.fileName() << " : " << resf.errorString();
        throw "Open resource";
	}
	try {
	sndFile = sf_open_virtual((SF_VIRTUAL_IO *)resf, SFM_READ, &m_sndInfo, (void *)&resf);
	} catch(...)
	{

	}
	if(NULL == sndFile)
	{
		qDebug() << "F:" << resf.fileName() << " : " << resf.errorString();
		throw "open snd file";
	}
	// Check format - 16bit PCM
	if (m_sndInfo.format != (SF_FORMAT_WAV | SF_FORMAT_PCM_16))
	{
		fprintf(stderr, "Input should be 16bit Wav\n");
		sf_close(sndFile);
		throw;
	}

	// Check channels - mono
	if (m_sndInfo.channels != 1) {
		fprintf(stderr, "Wrong number of channels\n");
		sf_close(sndFile);
		throw;
	}

	// Allocate memory
	m_buffer = new short[m_sndInfo.frames * sizeof(short)];
	if (m_buffer == NULL) {
		fprintf(stderr, "Could not allocate memory for file\n");
		sf_close(sndFile);
		throw;
	}

	// Load data
	long numFrames = sf_readf_short(sndFile, m_buffer, m_sndInfo.frames);

	// Check correct number of samples loaded
	if (numFrames != m_sndInfo.frames) {
		fprintf(stderr, "Did not read enough frames for source\n");
		sf_close(sndFile);
		delete [] m_buffer;
		m_buffer = 0;
		throw;
	}

	m_format.bits = 16;
	m_format.byte_format = AO_FMT_LITTLE;
	m_format.channels = m_sndInfo.channels;
	m_format.rate = m_sndInfo.samplerate;
	m_format.matrix = 0;

	printf("Read %ld frames from %s, Sample rate: %d, Length: %fs\n",
		numFrames, filename.toLocal8Bit().data(), m_sndInfo.samplerate, (float)numFrames/m_sndInfo.samplerate);

	resf.close();
	return;
}
