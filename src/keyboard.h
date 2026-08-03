#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <QThread>
#include <QPainter>
#include <QRect>

#include "TKSound.h"
#include "Exception.h"

typedef enum
{
	K_RET,
	K_RUN,
	K_STORE,
	K_LOAD,
	K_RESET,
	K_C,
	K_D,
	K_E,
	K_F,
	K_ADRSET,
	K_8,
	K_9,
	K_A,
	K_B,
	K_RPUS,
	K_4,
	K_5,
	K_6,
	K_7,
	K_RMIN,
	K_0,
	K_1,
	K_2,
	K_3,
	K_WINC,

	SW0,
	SW1,

	DISPLAY0,
	DISPLAY1,
	DISPLAY2,
	DISPLAY3,
	DISPLAY4,
	DISPLAY5,
	DISPLAY6,
	DISPLAY7,

	ROM0,
	ROM1,
	ROM2,
	ROM3,

	CPU,
	D8228,
	D8255,
	D8212,

	RAM0,
	RAM1,
	RAM2,
	RAM3,
	RAM4,
	RAM5,
	RAM6,
	RAM7,

	PATCH,
	QUARZ,

	MAX_REGIONS
} t_keycode;

#define KFX   504
#define KFY   183
#define KFW   214
#define KFH   210

#define KX   37
#define KY   37
#define KXD     6
#define KYD     6

#define XX(x) ((x)*KX)
#define DX(x) ((x)*KXD)
#define XXX(x) (XX(x)+DX(x))

#define YY(y) ((y)*KY)
#define DY(y) ((y)*KYD)
#define YYY(y) (YY(y)+DY(y))

#define SY1 287
#define SX1 25
#define SY2 332
#define SX2 25

#define SR(k,y,x)  new CKey( k, QRect(KFX + XXX(x), KFY + YYY(y), KX, KY))
#define CP(k,rec,tog)  new Chip(k, rec,tog)

#define D7X  444
#define D7Y   28

#define D7W  30
#define D7H  47
#define D7S   4
#define D7T  15

#define DPR(x)    QRect(D7X + (x)*(D7W+D7S)+((x)>3?D7T:0),D7Y,D7W,D7H)
#define DP(k)   new CKey(k,DPR(k-DISPLAY0))

class MyClient;

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

class CKey: public QRect
{
public:
	CKey(t_keycode key, const QRect& rect, bool tb = false) :
			QRect(rect), m_code(key), m_state(false), m_over(false), m_tb(tb)
	{
	}

	~CKey()
	{

	}

	t_keycode key(void) const
	{
		return m_code;
	}

	bool state(void) const
	{
		return m_state;
	}

	virtual void setState(bool to)
	{
		m_state = to;
	}

	bool toggle(void);
	bool isToggle(void) const
	{
		return m_tb;
	}
	bool over(void) const
	{
		return m_over;
	}
	void setover(bool to)
	{
		m_over = to;
	}
protected:
	const t_keycode m_code;
	bool m_state;
	bool m_over;
	bool m_tb;
};

class Chip : public CKey
{
public:
	Chip(t_keycode key, const QRect& rect, bool tb = false);
	virtual ~Chip();
	virtual void setState (bool to);
protected:
	static TKSound m_sndChip;
};


class Seg7display: public QRect
{
public:
	Seg7display(const QRect & rect) :
			QRect(rect), m_val(0)
	{
	}
	void draw(QPainter & dc);
	typedef enum
	{
		SEG_A = 0x01,
		SEG_B = 0x02,
		SEG_C = 0x04,
		SEG_D = 0x08,
		SEG_E = 0x10,
		SEG_F = 0x20,
		SEG_G = 0x40,
		SEG_DP = 0x80
	} t_segment;
	unsigned char getVal(void) const
	{
		return m_val;
	}
	unsigned char setVal(unsigned char val)
	{
		unsigned char ret = m_val;
		m_val = val;
		return ret;
	}

protected:
	unsigned char m_val;
};

#endif // KEYBOARD_H
