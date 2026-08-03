#ifndef PORT_H
#define PORT_H

#include <QAbstractButton>
#include "Exception.h"

class Port : public QAbstractButton
{
    Q_OBJECT
public:
    explicit Port(QWidget *parent = 0);
    typedef enum {
        INPUT,OUTPUT
    }t_direction;

    void setdir(t_direction d) { if(m_dir != d) {m_dir = d; emit doupdate();}}
    void setState(bool s) { if(m_state != s) {m_state=s; emit doupdate();}}
    operator unsigned char () const { return m_state;}

signals:
    void doupdate(void);
public slots:
    void onUpdate(void) { update();}
protected:
    virtual void paintEvent(QPaintEvent *e);
    virtual QSize sizeHint(void) const;
    t_direction m_dir;
    bool m_state;
    QPixmap m_i1,m_i0,m_o1,m_o0;
};

#endif // PORT_H
