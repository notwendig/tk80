#include "port.h"
#include <QPainter>
#include <QPen>
#include <QPaintEvent>

Port::Port(QWidget *parent) :
    QAbstractButton(parent)
  ,m_dir(INPUT)
  ,m_state(false)
  ,m_i1(":/images/i1")
  ,m_i0(":/images/i0")
  ,m_o1(":/images/o1")
  ,m_o0(":/images/o0")
{
    connect(this,SIGNAL(doupdate()),this,SLOT(onUpdate()));
}

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-parameter"
//#pragma clang diagnostic pop

void Port::paintEvent(QPaintEvent *pe)
{
    QPainter painter(this);
    painter.drawPixmap(0,0, m_dir ? (m_state ? m_i1: m_i0): (m_state ? m_o1:m_o0));
}
#pragma clang diagnostic pop

QSize Port::sizeHint(void) const
{

    return QSize( childrenRect().width(),childrenRect().height());
}

