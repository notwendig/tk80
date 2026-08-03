#ifndef MYCLIENT_H
#define MYCLIENT_H

#include <QtGui>
#include <pthread.h>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QMainWindow>
#include <QWidget>

#include "Exception.h"

#include "cpu.h"
#include "keyboard.h"
#include "dialog8255.h"
#include "mymemory.h"
#include "TKSound.h"


class MyClient: public QWidget
{
Q_OBJECT
    friend class TK80MainWindow;
public:
  MyClient (QMainWindow * mw);
  ~MyClient ();

public slots:
  void loadimage (void);
  void saveimage (void);
protected slots:
  void on8255(void);
  void display(unsigned short, unsigned char);
  void setPower(bool to);

protected:

  void OnKey (CKey &key, bool pressed=false);

  QMainWindow *m_parent;

  virtual void paintEvent (QPaintEvent *event);
  virtual void mouseMoveEvent (QMouseEvent * event);
  virtual void mousePressEvent (QMouseEvent * event);
  virtual void mouseReleaseEvent (QMouseEvent * event);

  static CKey* m_region[MAX_REGIONS];

   QPixmap m_bgrimage;
   QPixmap m_bgrimageinv;
  Qt::MouseButtons m_msbuttons;
  // static BYTE m_keymap[3];

  TKSound m_sndPowerOn;
  TKSound m_sndPowerOff;
  TKSound m_sndKey;
  TKSound m_sndSwitch;

  unsigned m_tapebyte;
  int m_tapebit;

  Seg7display m_display[8];
  Mpu   m_mpu;
  Z8255 m_z8255;
  cpu   m_cpu;
};


#endif // MYCLIENT_H
