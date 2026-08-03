#include "dialog8255.h"
#include "ui_dialog8255.h"
#include "myclient.h"

Z8255::Z8255(QWidget *parent)
  :QDialog(parent)
  ,ui(new Ui::Z8255)
  ,m_ctrl(0)
  ,m_PA(0)
  ,m_PB(0)
  ,m_PC(0)
{
    ui->setupUi(this);
    connect(this, SIGNAL(sigchanged(void)),this, SLOT(dochanged(void)));
    reset();
}

Z8255::~Z8255()
{
    delete ui;
}

void Z8255::reset(void)
{
  m_ctrl=0;
  m_PA=0;
  m_PB=0;
  m_PC=0;
}

void Z8255::setCtrl(unsigned char val)
{

    m_ctrl = val;
    ui->ctrl->display(val);
    if(val & 0x80) // set mode
    {
        unsigned char modeA = (val >> 5) & 0x03;
        unsigned char modeB = (val >> 2) & 0x01;
        switch(modeA) // mode 0
        {
            case 0:
                ui->modeA->setText("ModeA 0: Basic Input/Output");
                ui->A0->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);
                ui->A1->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);
                ui->A2->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);
                ui->A3->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);
                ui->A4->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);
                ui->A5->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);
                ui->A6->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);
                ui->A7->setdir(val & 0x10 ? Port::INPUT:Port::OUTPUT);

                ui->C4->setdir(val & 0x08 ? Port::INPUT:Port::OUTPUT);
                ui->C5->setdir(val & 0x08 ? Port::INPUT:Port::OUTPUT);
                ui->C6->setdir(val & 0x08 ? Port::INPUT:Port::OUTPUT);
                ui->C7->setdir(val & 0x08 ? Port::INPUT:Port::OUTPUT);

                break;
            case 1:
                ui->modeA->setText("ModeA 1: Strobed Input/Output");
                break;
            case 2:
            case 3:
                ui->modeA->setText("ModeA 2: Bi Directional Bus");
                break;
        }
        switch(modeB) // mode 0
        {
            case 0:
                ui->modeB->setText("ModeB 0: Basic Input/Output");
                ui->B0->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);
                ui->B1->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);
                ui->B2->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);
                ui->B3->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);
                ui->B4->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);
                ui->B5->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);
                ui->B6->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);
                ui->B7->setdir(val & 0x02 ? Port::INPUT:Port::OUTPUT);

                ui->C0->setdir(val & 0x01 ? Port::INPUT:Port::OUTPUT);
                ui->C1->setdir(val & 0x01 ? Port::INPUT:Port::OUTPUT);
                ui->C2->setdir(val & 0x01 ? Port::INPUT:Port::OUTPUT);
                ui->C3->setdir(val & 0x01 ? Port::INPUT:Port::OUTPUT);

                break;
            case 1:
                ui->modeB->setText("ModeB 1: Strobed Input/Output");
                break;
        }

    }
}

 void Z8255::dochanged(void)
 {
     update();
 }

void Z8255::setA(unsigned char val)
{
    m_PA = val;
    ui->A0->setState(val & 0x01);
    ui->A1->setState(val & 0x02);
    ui->A2->setState(val & 0x04);
    ui->A3->setState(val & 0x08);
    ui->A4->setState(val & 0x10);
    ui->A5->setState(val & 0x20);
    ui->A6->setState(val & 0x40);
    ui->A7->setState(val & 0x80);
}

void Z8255::setB(unsigned char val)
{
    m_PB = val;
    ui->B0->setState(val & 0x01);
    ui->B1->setState(val & 0x02);
    ui->B2->setState(val & 0x04);
    ui->B3->setState(val & 0x08);
    ui->B4->setState(val & 0x10);
    ui->B5->setState(val & 0x20);
    ui->B6->setState(val & 0x40);
    ui->B7->setState(val & 0x80);
}

void Z8255::setC(unsigned char val)
{
    m_PC = val;
    ui->C0->setState(val & 0x01);
    ui->C1->setState(val & 0x02);
    ui->C2->setState(val & 0x04);
    ui->C3->setState(val & 0x08);
    ui->C4->setState(val & 0x10);
    ui->C5->setState(val & 0x20);
    ui->C6->setState(val & 0x40);
    ui->C7->setState(val & 0x80);
}

unsigned char Z8255::getA(void) /*const*/
{
    unsigned char x = 0xFF;
    x &= (m_PC & 0x10) ? 0xFF : m_keymap[0];
    x &= (m_PC & 0x20) ? 0xFF : m_keymap[1];
    x &= (m_PC & 0x40) ? 0xFF : m_keymap[2];

    return m_PA = x;
}

unsigned char Z8255::getB(void) const { return m_PB;}
unsigned char Z8255::getC(void) const { return m_PC;}

unsigned char& Z8255::operator [] (int idx)
{
    return m_keymap[idx%3];
}


