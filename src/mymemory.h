#ifndef MEMORY_H
#define MEMORY_H

#include "CustomDrawingDelegate.h"

#include <QDialog>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QTimer>
#include <QFile>

enum {
	M_ADDR,
	M_SPARE0,
	M_HEX,
	M_SPARE1=18,
	M_ASCII
};

namespace Ui
{
  class MyMemory;
}

typedef enum {
	RomStart = 0x0000,
	EEPStart = 0x0300,
	RamStart = 0x8000
} memstart_t;

typedef enum {
	RomSize = 0x0300,
	EEPSize = 0x0100,
	RamSize = 0x0400
} memsite_t;

typedef enum  { SRAM, ROM, EEPROM } memtype_t;


class MyMemory: public QDialog
{
	friend class Mpu;
	Q_OBJECT
public:
	MyMemory(unsigned short addr, unsigned short size, memtype_t type, QWidget * parent);



	unsigned short getStart(void) const { return m_base;}
	unsigned short getSize(void) const { return m_size;}
	memtype_t      getType(void) const { return m_type;}

	unsigned char wr(unsigned short addr, unsigned char byte, bool overwrite=false);

	unsigned char rd(unsigned short addr) const;
	unsigned char  read(unsigned short offset) const;
	bool			hasChanged(unsigned offset);
	bool           isWriteable(void) const { return m_writeenabled;}

	//unsigned char write(unsigned short addr, unsigned char byte);
	static const char *const m_label[3];

public slots:
	void onchanged(QModelIndex);
	void writeenabled(bool);

signals:
	void sidchanged(QModelIndex);

protected:

	unsigned short m_base;
	unsigned short m_size;
	memtype_t      m_type;
	bool           m_writeenabled;
	unsigned char *m_mem;
	unsigned char *m_mod;
	QWidget       *parent;


private:
	Ui::MyMemory *ui;
	CustomItemModel *m_model;
	CustomDrawingDelegate   *m_delegate;
};

typedef QMap<unsigned short, class MyMemory*> memmap_t;

class Mpu : public QObject
{
	friend class TK80MainWindow;
	Q_OBJECT
public:
	Mpu(QWidget* parent);
	~Mpu ();

	MyMemory * addMem(unsigned short startaddr, unsigned short size, memtype_t type);
	void delMem(unsigned short startaddr);

	unsigned char rd(unsigned short addr) const;
	unsigned char wr(unsigned short addr, unsigned char byte);


	unsigned short load(const QString &file, unsigned addr=0x10000);

	bool WriteEnabled(void);

	bool setGUI(unsigned short addr, bool to);
protected:
	unsigned short loadbin(QFile& file, unsigned addr);
	unsigned short loadihex(QFile& file);
	uint8_t  getHexDigit(QTextStream& txt);
	uint8_t  getHexByte(QTextStream& txt);
	uint16_t getHexWord(QTextStream& txt);

public slots:
	void oneeprom(void);
	void onrom(void);
	void onsram(void);
private:
	MyMemory* getBlock(unsigned short addr) const;
	memmap_t m_map;
	QWidget* m_parent;
	bool 	m_globWrite;

};


#endif // MEMORY_H
