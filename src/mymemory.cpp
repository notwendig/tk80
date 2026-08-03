

#include "mymemory.h"
#include "CustomDrawingDelegate.h"
#include "ui_memorydump.h"

#include <QString>
#include <QListView>
#include <QTextStream>
#include <QInputDialog>
#include <QByteArray>
#include <strings.h>
#include <cerrno>
#include <fcntl.h>           /* Definition of AT_* constants */
#include <unistd.h>

const char * const MyMemory::m_label[3] = { "Static Rondom Access Memory", "Read Only Memory", "Electrically Erasable Programmable Read-Only Memory"};

MyMemory::MyMemory(unsigned short addr, unsigned short size, memtype_t type, QWidget * parent)
	 :QDialog(parent)
	 ,m_base(addr)
	 ,m_size(size)
	 ,m_type(type)
	 ,m_writeenabled(type == SRAM ? true:false)
	 ,m_mem(new unsigned char[size])
	 ,m_mod(new unsigned char[size>>3])
	 ,ui(new Ui::MyMemory)
 {
    ui->setupUi(this);
    setWindowTitle("MyMemory");
    memset(m_mem,0xFF,size);
    memset(m_mod,0xFF,size>>3);

	m_delegate = new CustomDrawingDelegate(this);
	ui->tableView->setItemDelegate(m_delegate);

	m_model = new CustomItemModel((size+15)/16,4+16,this);
	m_model->setHeaderData(M_ADDR, Qt::Horizontal, QObject::tr("ADDR"));
	m_model->setHeaderData(M_SPARE0, Qt::Horizontal, QObject::tr(""));
	QString l;
	int i;
	for(i= 0; i < 16; i++)
	{
        l=QString("%1").arg(i,2,16,QChar('0'));
		m_model->setHeaderData(M_HEX+i, Qt::Horizontal, l);
	}
	m_model->setHeaderData(M_SPARE1, Qt::Horizontal, QObject::tr(""));
	m_model->setHeaderData(M_ASCII, Qt::Horizontal, QObject::tr("0123456789ABCDEF"));
	ui->tableView->setModel(m_model);

	int w = 2;
	for(i = M_ADDR; i <= M_ASCII; i++)
	{
		ui->tableView->resizeColumnToContents(i);
		w += ui->tableView->columnWidth(i);
	}

	QRect rect = ui->tableView->geometry();
	rect.setWidth(w);
	ui->tableView->setGeometry(rect);

	connect(this, SIGNAL(sidchanged(QModelIndex)),this, SLOT(onchanged(QModelIndex)));
	ui->checkBox->setChecked(m_writeenabled);
	ui->checkBox->setEnabled(!m_writeenabled && type != ROM);

 }

void MyMemory::onchanged(QModelIndex i)
{
    ui->tableView->update(i);
}

void MyMemory::writeenabled(bool to)
{
    m_writeenabled = to;
}


unsigned char MyMemory::wr(unsigned short addr, unsigned char byte, bool overwrite)
{
	static unsigned char dummy;
	unsigned short offset = addr - m_base;
	if( (overwrite | m_writeenabled) && addr >= m_base && offset < m_size)
	{
		unsigned char b = m_mem[offset];
		m_mem[offset] = byte;
		if( b != byte)
		{
			m_mod[offset>>3] = 1 << (offset & 7);
			if(isVisible())
			{
				int row = offset/16;
				int col = offset%16;
				QModelIndex  i = m_model->index(row,M_HEX + col);
				emit sidchanged(i);
				i = m_model->index(row,M_ASCII);
				emit sidchanged(i);
			}
		}
		return m_mem[addr-m_base];
	}
	dummy = 0xFF;
	return dummy;
}

unsigned char MyMemory::rd(unsigned short addr) const
{
	if( addr >= m_base && addr < (m_base + m_size))
		return m_mem[addr-m_base];
	return 0xFF;
}
bool MyMemory::hasChanged(unsigned offset)
{
	bool res = m_mod[offset >> 3] & (1 << (offset & 7));
    m_mod[offset >> 3] &= !res;
	return res;
}

unsigned char MyMemory::read(unsigned short offset) const
{
	return offset < m_size ? m_mem[offset] : 0xFF;
}

uint16_t Mpu::loadbin(QFile& file, uint addr)
{
	if(addr >= 0x10000)
		addr = QInputDialog::getInt ( 0, QString("Load address"), QString("Addr:"), 0, 0, 0xFFFF, 1);

	while(!file.atEnd())
	{
		MyMemory *mem = getBlock(addr);
		if(!mem)
			throw "Memory out of range";
		addr -= mem->m_base;
		if(addr > mem->m_size)
			throw "Memory out of range";
		uint8_t c;
		if(!file.read((char*)&c,1))
			throw "bin file read error";
		mem->wr(addr,c,m_globWrite);
		addr++;
	}
	return addr;
}

uint8_t  Mpu::getHexDigit(QTextStream& txt)
{
	char digit;

	txt >> digit;

	if(txt.atEnd())	throw "IHex Read error.";

	if( !isxdigit(digit)) throw "iHex not a hex digit";

	digit = toupper(digit) - '0';
	digit -= (digit > 9) ? ('A' - '9' - 1) : 0;
	return digit;
}

uint8_t  Mpu::getHexByte(QTextStream& txt)
{
	uint8_t b = (getHexDigit(txt) << 4) ;
			b += getHexDigit(txt);
	return b;
}

uint16_t Mpu::getHexWord(QTextStream& txt)
{
	uint16_t w = (getHexByte(txt) << 8) + getHexByte(txt);
	return w;
}

uint16_t  Mpu::loadihex(QFile& file) {
	unsigned short ret = 0;

	while (!file.atEnd() )
	{
		QByteArray line = file.readLine();
		QTextStream txt(line);
		txt.setIntegerBase (16);
		char  mark;
		txt.skipWhiteSpace();
		txt >> mark;
		if(mark == ':')
		{
			uint8_t  chs = 0;
			uint8_t len = getHexByte(txt);
			uint16_t addr = getHexWord(txt);
			uint8_t type = getHexByte(txt);


			if(0 == type)
			{
				chs += len + type + (addr & 0xFF) + (addr >> 8);

				for(int n = addr; n < addr+len; n++)
				{
					uint8_t tmp = getHexByte(txt);
					MyMemory *mem = getBlock(n);
					if(!mem)
						throw "Memory out of range";

					if(n < mem->m_base || n - mem->m_base > mem->m_size)
						throw "Memory out of range";

					mem->wr(n,tmp,m_globWrite);
					chs += tmp;
				}
				chs += getHexByte(txt);
				if(chs) throw "ihex line check sum error";

			} else if( 1 == type)
			{
				ret = 0;
			} else throw "Unknown ihex line type";
		}
		else
			throw "Unknown ihex line start";
	}
	return ret;
}

Mpu::Mpu(QWidget* parent)
: m_parent(parent)
, m_globWrite(true)
{
	addMem(RomStart, RomSize, ROM);
	addMem(EEPStart, EEPSize, EEPROM);
	addMem(RamStart, RamSize, SRAM);

    if(access("tk-80.hex",R_OK)==F_OK)
		load("tk-80.hex");
	else
        load(":/roms/tk-80.bin",0);

    if(access("eeprom.hex",R_OK)==F_OK)
		load("eeprom.hex");
	m_globWrite = false;
}


MyMemory *Mpu::addMem(unsigned short addr, unsigned short size, memtype_t type)
{
	 MyMemory *ret = 0;

	 memmap_t::iterator i = m_map.find(addr);
	 if(i == m_map.end())
	 {
		 ret = new MyMemory(addr, size, type, m_parent);
		 m_map[addr] = ret;
	 }
	 return ret;
}

Mpu::~Mpu()
{
	m_map.clear();
}

bool Mpu::WriteEnabled(void)
{
	return true;
}


MyMemory* Mpu::getBlock(unsigned short addr) const
{
	MyMemory *tmp = 0;

	memmap_t::const_iterator i;
	for(i = m_map.begin(); i != m_map.end();i++)
	{
		int off = addr - i.value()->getStart();
		if( off >= 0 && off < i.value()->getSize())
		{
			tmp = i.value();
			break;
		}
	}
	return tmp;
}


unsigned char Mpu::rd(unsigned short addr) const
{
	const MyMemory *tmp = getBlock(addr);
	if(tmp)
	{
		return tmp->rd(addr);
	}
	return 0xFF;
}

unsigned char Mpu::wr(unsigned short addr, unsigned char byte)
{
	MyMemory *tmp = getBlock(addr);
	if(tmp)
	{
		return tmp->wr(addr,byte);
	}
	return 0xFF;
}


unsigned short  Mpu::load(const QString &filename, unsigned addr)
{

	unsigned short ret = 0;

		QByteArray   bytes  = filename.toLocal8Bit();
		char * ptr    = bytes.data();
		char * ext    = strrchr(ptr,'.');

		if(ext)
		{
			ext++;
			QFile file(ptr);
			if(file.open(QIODevice::ReadOnly))
			{
				if(!strcasecmp(ext,"hex")) ret = loadihex(file);
				else if(!strcasecmp(ext,"bin")) ret = loadbin(file,addr);
				else throw "Unknown file format";
			}
			else
				perror("Buildin rom file");
			file.close();
		}
	return ret;
}

bool Mpu::setGUI(unsigned short addr, bool to)
{
	MyMemory* dlg = getBlock(addr);
	if(dlg)
	{
		dlg->setVisible ( to);
	}
	return to;
}

void Mpu::oneeprom(void)
{
	setGUI(EEPStart, true);
}

void Mpu::onrom(void)
{
	setGUI(RomStart, true);
}

void Mpu::onsram(void)
{
	setGUI(RamStart, true);
}
