#include "cpu.h"
#include <QMap>
#include <QDebug>
#include <iostream>

#include <unistd.h>
#include "dialog8255.h"

cpu::cpu(Mpu& mpu, Z8255 &z8255, QWidget *parent)
    :Z80(Intel8080)
    ,m_mpu(mpu)
    ,m_z8255(z8255)
    ,m_parent(parent)
    ,m_reset(false)
    ,m_single(0)
{
}

cpu::~cpu()
{
    setPower(false);
}

Z80Bus::data_t cpu::rd(Z80Bus::address_t Addr) const
{
    return m_mpu.rd(Addr);
}

void cpu::wr(Z80Bus::address_t Addr, Z80Bus::data_t data)
{
    m_mpu.wr(Addr,data);
}



Z80Bus::data_t cpu::io_in(Z80Bus::address_t Port)
{
    uint8_t res= 0xff;

    switch (Port&0xFF) {
        case Z8255_PORTA: res = m_z8255.getA(); break;
        case Z8255_PORTB: res = m_z8255.getB(); break;
        case Z8255_PORTC: res = m_z8255.getC(); break;
        case Z8255_CONTROL:
        default:
            break;
    }

    return res;
}

void cpu::io_out(Z80Bus::address_t Port, Z80Bus::data_t Value)
{

    //int idx ;
    switch (Port&0xFF) {
    case Z8255_PORTA:  m_z8255.setA(Value); break;
    case Z8255_PORTB:  m_z8255.setB(Value);break;
    case Z8255_PORTC:  m_z8255.setC(Value);break;
    case Z8255_CONTROL:m_z8255.setCtrl(Value);break;
        break;
    default:
        break;
    }
}

void cpu::single(bool state)
{
    m_single = state;
}

uint16_t cpu::bus(Z80Bus &iobus)
{

    // M1 opcode zycle
    if( iobus.check(RD|M1|MEMREQ))
    {
        //cerr << *this << endl;

        iobus = rd(iobus);

        if( (Z80Bus::data_t)iobus == 0xFB )
            asm("nop");

        // EI 0xFB turn LOW, RET 0xC9 turn HIGHT
        static int  intff = 0;

        intff <<= 1;
        intff |= ((Z80Bus::data_t)iobus & 0x10);	//010X 0000   EI,RET,X

        if((intff & 0x60) == 0x40 && m_single && (IFF() & 1))
        {
            iobus.setPin(INTREQ,true);
            cerr << *this << endl;
            intff = 0;

        } else
            iobus.setPin(INTREQ, false);

        if(m_reset)
        {
            iobus.setPin(RESET, true);
            m_reset = false;
            m_z8255.reset();
            iobus  = (Z80Bus::data_t)0;
        }
        return 0;
    }
    // Mem read zycle
    if(iobus.check(RD|MEMREQ))
    {
        iobus = rd(iobus);
        return 0;
    }
    // Mem write zycle
    if(iobus.check(WR|MEMREQ))
    {
        wr(iobus, iobus);
        if((Z80Bus::address_t)iobus >= 0x83F8 && (Z80Bus::address_t)iobus <= 0x83FF)
          emit display((Z80Bus::address_t)iobus - 0x83F8,(Z80Bus::data_t)iobus);
        return 0;
    }
    // interrupt ack cycle
    if(iobus.check(RD|IOREQ|M1))
    {
        iobus = (Z80Bus::data_t)0xFF;//rd(iobus.address);
        return 0;
    }
    // input operation
    if(iobus.check(IOREQ|RD))
    {
        iobus = io_in(iobus);
        return 0;
    }
    // output operation
    if(iobus.check(IOREQ|WR))
    {
         io_out(iobus, iobus);
         return 0;
    }
    // refresch cycle.
    if(iobus.check(MEMREQ|REFRESH))
        return 0;
    //throw;
    return 1;
}
