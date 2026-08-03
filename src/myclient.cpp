
#include "myclient.h"

#include <unistd.h>
#include <QFile>
#include <QFileDialog>

CKey* MyClient::m_region[MAX_REGIONS] = {
    SR(K_RET, 0, 0),
    SR(K_RUN, 0, 1),
    SR(K_STORE, 0, 2),
    SR(K_LOAD, 0, 3),
    SR(K_RESET, 0, 4),
    SR(K_C, 1, 0),
    SR(K_D, 1, 1),
    SR(K_E, 1, 2),
    SR(K_F, 1, 3),
    SR(K_ADRSET, 1, 4),
    SR(K_8, 2, 0),
    SR(K_9, 2, 1),
    SR(K_A, 2, 2),
    SR(K_B, 2, 3),
    SR(K_RPUS, 2, 4),
    SR(K_4, 3, 0),
    SR(K_5, 3, 1),
    SR(K_6, 3, 2),
    SR(K_7, 3, 3),
    SR(K_RMIN, 3, 4),
    SR(K_0, 4, 0),
    SR(K_1, 4, 1),
    SR(K_2, 4, 2),
    SR(K_3, 4, 3),
    SR(K_WINC, 4, 4),
    new CKey( SW0, QRect(SX1, SY1, 38, 22) ,true),
    new CKey( SW1, QRect(SX2, SY2, 38, 22) ,true),    // switches
    DP(DISPLAY0), DP(DISPLAY1), DP(DISPLAY2), DP(DISPLAY3),
    DP(DISPLAY4), DP(DISPLAY5), DP(DISPLAY6), DP(DISPLAY7),
    CP(ROM0, QRect(20, 26, 50, 80) ,true),
    CP(ROM1, QRect(89, 26, 46, 80) ,true),
    CP(ROM2, QRect(149, 26, 46, 80) ,true),
    CP(ROM3, QRect(210, 26, 46, 80) ,true),
    new CKey( CPU, QRect(123, 227, 30, 119)),
    new CKey( D8228, QRect(202, 236, 82, 32)),
    new CKey( D8255, QRect(315, 237, 117, 30)),
    new CKey( D8212, QRect(325, 34, 27, 70)),
    CP(RAM0, QRect( 22, 124, 43, 74) ,true),
    CP(RAM1, QRect( 65, 125, 41, 74) ,true),
    CP(RAM2, QRect(106, 126, 42, 74) ,true),
    CP(RAM3, QRect(148, 127, 46, 74) ,true),
    CP(RAM4, QRect(194, 128, 43, 74) ,true),
    CP(RAM5, QRect(237, 129, 43, 74) ,true),
    CP(RAM6, QRect(281, 130, 40, 74) ,true),
    CP(RAM7, QRect(321, 130, 40, 74) ,true),
    new CKey( PATCH,QRect(340, 304,130, 93)),
    new CKey( QUARZ,QRect(  8, 231,24, 20))
};


void MyClient::display(unsigned short idx, unsigned char data)
{
    if(idx < 8)
    {
        m_display[idx].setVal(data);
        update(m_display[idx]);
    }
}

MyClient::MyClient(QMainWindow * parent)
    : m_parent(parent)
    , m_bgrimage(":/images/tk80.png")
    , m_bgrimageinv(":/images/tk80inv.png")
    , m_msbuttons(Qt::NoButton)
    , m_display{Seg7display(*m_region[DISPLAY0]),
                Seg7display(*m_region[DISPLAY1]),
                Seg7display(*m_region[DISPLAY2]),
                Seg7display(*m_region[DISPLAY3]),
                Seg7display(*m_region[DISPLAY4]),
                Seg7display(*m_region[DISPLAY5]),
                Seg7display(*m_region[DISPLAY6]),
                Seg7display(*m_region[DISPLAY7])}
    , m_mpu((QWidget*)this)
    , m_z8255((QWidget*)this)
    , m_cpu(m_mpu, m_z8255, (QWidget *)this)
{
    m_z8255[0] = m_z8255[1] = m_z8255[2] = 0xff;
    m_z8255.setA(0xFF);
    // m_region[ROM3]->setState(true);


    m_sndPowerOn.load(":/sounds/poweron.wav");
    m_sndPowerOff.load(":/sounds/poweroff.wav");
    m_sndKey.load(":/sounds/key.wav");
    m_sndSwitch.load(":/sounds/switch.wav");
    setFixedSize(m_bgrimage.width(), m_bgrimage.height());
    setMouseTracking(true);
    connect(&m_cpu,SIGNAL(display(unsigned short,unsigned char)),this,SLOT(display(unsigned short,unsigned char)));
}

MyClient::~MyClient ()
{
    setPower(false);
}

void MyClient::setPower(bool to)
{
    if(to) m_sndPowerOn.play();
    else   m_sndPowerOff.play();
    m_cpu.setPower(to);
    usleep(100);
    update();
}

void MyClient::paintEvent(QPaintEvent * pe)
{
    QRect r(pe->rect());
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::magenta);
    painter.drawPixmap(r, m_bgrimage, r);

    for (int i = 0; i < MAX_REGIONS; i++)
    {
        if(r.intersects(*m_region[i]))
        {
            if(m_cpu.isRunning() && (i >= DISPLAY0) && (i <= DISPLAY7))
            {
                m_display[i-DISPLAY0].draw(painter);
            } //else
            {
                if(m_region[i]->over() && !m_region[i]->isToggle())
                    painter.drawRect(*m_region[i]);
                if (m_region[i]->state())
                    painter.drawPixmap(*m_region[i], m_bgrimageinv, *m_region[i]);
            }
        }
    }
}

void MyClient::mouseMoveEvent(QMouseEvent * event)
{
    for (int i = 0; i < MAX_REGIONS; i++)
    {
        if(m_region[i]->contains(event->pos()))
        {
            if(!m_region[i]->over())
            {
                m_region[i]->setover(true);
                update(*m_region[i]);
            }
            if(!m_region[i]->state() && (event->buttons() & Qt::LeftButton))
            {
                m_region[i]->setState(true);
                update(*m_region[i]);
                OnKey(*m_region[i]);
            }
        } else
        {
            if(!m_region[i]->isToggle() && m_region[i]->state())
            {
                m_region[i]->setState(false);
                m_z8255[0] = m_z8255[1] = m_z8255[2] = 0xff;
                m_z8255.setA(0xFF);
                update(*m_region[i]);
            }

            if( m_region[i]->over())
            {
                m_region[i]->setover(false);
                update(*m_region[i]);
            }
        }
    }
}

void MyClient::mousePressEvent(QMouseEvent * event)
{

    if (event->button() == Qt::LeftButton)
    {
        for (int i = 0; i < MAX_REGIONS; i++)
        {
            if (m_region[i]->contains(event->pos()))
            {
                OnKey(*m_region[i],true);
                update(*m_region[i]);
                break;
            }
        }
    }
}

void MyClient::mouseReleaseEvent(QMouseEvent * event)
{
    if (event->button() == Qt::LeftButton)
    {
        for (int i = 0; i < MAX_REGIONS; i++)
        {
            if( m_region[i]->state() && !m_region[i]->isToggle())
            {
                OnKey(*m_region[i]);
                update(*m_region[i]);
            }
        }
        m_z8255[0] = m_z8255[1] = m_z8255[2] = 0xff;
        m_z8255.setA(0xFF);
    }
}

void MyClient::OnKey(CKey &key, bool pressed)
{
    switch (key.key())
    {
        case K_0:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0xfe; m_z8255.setA(0xFE);
            }
            break;
        case K_1:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0xfd; m_z8255.setA(0xFD);
            }
            break;
        case K_2:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0xfb; m_z8255.setA(0xFB);
            }
            break;
        case K_3:
            key.setState(pressed);

            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0xf7; m_z8255.setA(0xF7);
            }
            break;
        case K_4:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0xef; m_z8255.setA(0xEF);
            }
            break;
        case K_5:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0xdf; m_z8255.setA(0xDF);
            }
            break;
        case K_6:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0xbf; m_z8255.setA(0xBF);
            }
            break;
        case K_7:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[0] = 0x7f; m_z8255.setA(0x7F);
            }
            break;
        case K_8:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0xfe; m_z8255.setA(0xFE);
            }
            break;
        case K_9:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0xfd; m_z8255.setA(0xFD);
            }
            break;
        case K_A:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0xfb; m_z8255.setA(0xFB);
            }
            break;
        case K_B:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0xf7; m_z8255.setA(0xF7);
            }
            break;
        case K_C:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0xef; m_z8255.setA(0xEF);
            }
            break;
        case K_D:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0xdf; m_z8255.setA(0xDF);
            }
            break;
        case K_E:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0xbf; m_z8255.setA(0xBF);
            }
            break;
        case K_F:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[1] = 0x7f; m_z8255.setA(0x7F);
            }
            break;
        case K_RUN:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0xfe; m_z8255.setA(0xFE);
            }
            break;
        case K_RET:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0xfd; m_z8255.setA(0xFD);
            }
            break;
        case K_ADRSET:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0xfb; m_z8255.setA(0xFB);
            }
            break;
        case K_RMIN:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0xf7; m_z8255.setA(0xF7);
            }
            break;
        case K_RPUS:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0xef; m_z8255.setA(0xEF);
            }
            break;
        case K_WINC:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0xdf; m_z8255.setA(0xDF);
            }
            break;
        case K_STORE:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0xbf; m_z8255.setA(0xBF);
            }
            break;
        case K_LOAD:
            key.setState(pressed);
            if(key.state())
            {
                m_sndKey.play();
                m_z8255[2] = 0x7f; m_z8255.setA(0x7F);
            }
            break;
        case K_RESET:
            key.setState(pressed);
            m_cpu.setPower(!key.state());
            if(key.state())
                m_sndKey.play();
            break;
        case DISPLAY0:
        case DISPLAY1:
        case DISPLAY2:
        case DISPLAY3:
        case DISPLAY4:
        case DISPLAY5:
        case DISPLAY6:
        case DISPLAY7:
            {
                QRect r = key;
                for(int n = DISPLAY0; n <= DISPLAY7;n++)
                {
                    m_region[n]->setState(pressed);
                    r |= *(QRect*)m_region[n];
                }
                update(r);
            }
            break;
        case SW0:
            m_sndSwitch.play();
            if(pressed)
                key.toggle();
            break;
        case SW1:
            m_sndSwitch.play();
            if(pressed)
                m_cpu.single(key.toggle());
            break;
        case ROM0:
            if(pressed)
                key.toggle();
            break;
        case ROM1:
            if(pressed)
                key.toggle();
            break;
        case ROM2:
            if(pressed)
                key.toggle();
            break;
        case ROM3:
            if(pressed)
                key.toggle();
            break;
        case CPU:break;
        case D8228:break;
        case D8255:on8255();break;
        case D8212:break;
        case RAM0:
            if(pressed)
                key.toggle();
            break;
        case RAM1:
            if(pressed)
                key.toggle();
            break;
        case RAM2:
            if(pressed)
                key.toggle();
            break;
        case RAM3:
            if(pressed)
                key.toggle();
            break;
        case RAM4:
            if(pressed)
                key.toggle();
            break;
        case RAM5:
            if(pressed)
                key.toggle();
            break;
        case RAM6:
            if(pressed)
                key.toggle();
            break;
        case RAM7:
            if(pressed)
                key.toggle();
            break;
        case PATCH:
            break;
        case QUARZ:
          //  emit moveSpeed();
            break;
        default:
            m_z8255[0] = m_z8255[1] = m_z8255[2] = 0xff;
            break;
    }
    usleep(10);
}

void MyClient::on8255(void)
{
    m_z8255.show();
}

void MyClient::loadimage(void)
{
    QString fileName;
    fileName = QFileDialog::getOpenFileName(this,
                                            tr("Open Image"), "",
                                            tr("RAM/ROM (*.hex *.bin)"));
    if (!fileName.isEmpty())
        m_mpu.load(fileName);
}

void MyClient::saveimage(void)
{
}



