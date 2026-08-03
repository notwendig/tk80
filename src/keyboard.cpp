#include "keyboard.h"
#include <QFile>
#include <QDebug>

TKSound Chip::m_sndChip;

Chip::Chip(t_keycode key, const QRect& rect, bool tb) :
    CKey(key, rect, tb)
{
}

Chip::~Chip()
{

}

void Chip::setState (bool to)
{
    if(!m_sndChip.isLoad())
        m_sndChip.load(":/sounds/floop.wav");
    m_sndChip.play();
    CKey::setState(to);
}

void Seg7display::draw(QPainter & dc)
{
    static QColor col( 255, 0, 0, 200 );// Qt::red);
    QRect rect = (*(QRect *) this).adjusted(6, 10, -5, -9);    //(*(QRect*)this).adjusted(p<<1,p<<1,-p<<1,-p<<1);
    int h = rect.height() >> 1;
    QPen pen;    	// creates a default pen
    QPen oldpen = dc.pen();
    pen.setStyle(Qt::SolidLine);
    pen.setWidth(3);
    pen.setBrush(col);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCosmetic(true);
    dc.setPen(pen);
    // m_val = SEG_A|SEG_B|SEG_C|SEG_D|SEG_E|SEG_F|SEG_G|SEG_DP;
    // a
    if (m_val & SEG_A) {
        dc.drawLine(rect.left() + 2, rect.top(), rect.right(),
                    rect.top());
    }
    // b
    if (m_val & SEG_B) {
        dc.drawLine(rect.right(), rect.top() + 2, rect.right() - 1,
                    rect.top() + h - 1);
    }
    // c
    if (m_val & SEG_C) {
        dc.drawLine(rect.right() - 1, rect.top() + h + 1,
                    rect.right() - 2, rect.bottom() - 2);
    }
    // d
    if (m_val & SEG_D) {
        dc.drawLine(rect.left(), rect.bottom(), rect.right() - 2,
                    rect.bottom());
    }
    // e
    if (m_val & SEG_E) {
        dc.drawLine(rect.left() + 1, rect.top() + h + 1, rect.left(),
                    rect.bottom() - 2);
    }
    // f
    if (m_val & SEG_F) {
        dc.drawLine(rect.left() + 2, rect.top() + 2, rect.left() + 1,
                    rect.top() + h - 1);
    }
    // g
    if (m_val & SEG_G) {
        dc.drawLine(rect.left() + 1, rect.top() + h, rect.right() - 1,
                    rect.top() + h);
    }
    // dp
    if (m_val & SEG_DP) {
        dc.drawLine(rect.right() + 4, rect.bottom() - 2,
                    rect.right() + 3, rect.bottom());
    }
    dc.setPen(oldpen);
}

bool CKey::toggle (void)
{
  setState(m_state?false:true);
  return m_state;
}

