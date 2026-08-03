#ifndef CPU_H
#define CPU_H

#include "Z80.h"
#include "dialog8255.h"
#include "mymemory.h"

#include <QObject>

class cpu : public QDialog, public Z80
{
  Q_OBJECT
public:
    cpu(Mpu& mpu, Z8255 &z8255, QWidget *parent);
    virtual ~cpu();
    void reset(void) { m_reset = true;}
    void single(bool state);

signals:
    void display(unsigned short, unsigned char);

protected:
  //  friend QStream& operator << (QString& os, Z80& cpu);
    virtual uint16_t bus(Z80Bus &iobus);
    virtual Z80Bus::data_t rmem(Z80Bus::address_t  addr) const { return rd(addr);}

    void wr (Z80Bus::address_t addr, Z80Bus::data_t b); // Interface to Memory
    Z80Bus::data_t rd (Z80Bus::address_t addr) const; // Interface to Memory

    Z80Bus::data_t io_in (Z80Bus::address_t adr); // Interface for port input
    void io_out (Z80Bus::address_t adr, Z80Bus::data_t data); // Interface for Protn output


private:
    Mpu   &m_mpu;
    Z8255 &m_z8255;

    QWidget * m_parent;
    bool m_reset;
    bool m_single;

};

#endif // CPU_H
