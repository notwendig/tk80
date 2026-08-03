/*
 * TKSound.h
 *
 *  Created on: 18.04.2014
 *      Author: juergen
 */

#ifndef TKSOUND_H_
#define TKSOUND_H_

#include <string>
#include <ao/ao.h>
#include <sndfile.h>
#include <QString>
#include <QFile>

#include "Exception.h"

#define BUF_SIZE 4096
using namespace std;



class TKSound {
public:
	TKSound();
	virtual ~TKSound();
	void play(void);
	void load(const QString &input_filenamefile);
	bool isLoad(void) const { return m_buffer;}
protected:
	int m_default_driver;

	SF_INFO m_sndInfo;
	ao_sample_format m_format;
	short *m_buffer;
	pthread_t m_sthread;
	static void *sndthread(void* tks);

	void init()
	{
		static int isinit = 1;
		if(!--isinit)
			ao_initialize();
		else ++isinit;
	}
};

#endif /* TKSOUND_H_ */
