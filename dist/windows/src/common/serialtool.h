#ifndef SERIALTOOL_H
#define SERIALTOOL_H

#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>

class SerialTool
{
public:
    SerialTool();
    bool serialOpen();
    void serialClose();

    QSerialPort *m_serialport;
};

#endif // SERIALTOOL_H
