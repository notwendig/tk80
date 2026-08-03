#ifndef DIALOG8255_H
#define DIALOG8255_H

#include <QDialog>
#include "Exception.h"

namespace Ui {
    class Z8255;
}

#define Z8255_PORTA 0x00F8
#define Z8255_PORTB 0x00F9
#define Z8255_PORTC 0x00FA
#define Z8255_CONTROL 0x00FB

class Z8255 : public QDialog
{
    Q_OBJECT

public:
    Z8255(QWidget *parent = 0);
    ~Z8255();

    void reset(void);
    void setCtrl(unsigned char val);
    void setA(unsigned char val);
    void setB(unsigned char val);
    void setC(unsigned char val);
    unsigned char getA(void) /*const*/;
    unsigned char getB(void) const;
    unsigned char getC(void) const;
    unsigned char& operator [] (int idx);

signals:
    void sigchanged(void);

public slots:
    void dochanged(void);

private:
    Ui::Z8255 *ui;
    unsigned char m_ctrl;
    unsigned char m_PA;
    unsigned char m_PB;
    unsigned char m_PC;
    unsigned char m_keymap[3];
};

#endif // DIALOG8255_H
