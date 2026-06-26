#include "common/serialtool.h"
#include <QDebug>
#include <QProcessEnvironment>

SerialTool::SerialTool()
{
}

bool SerialTool::serialOpen()
{
    QString portName = QProcessEnvironment::systemEnvironment().value("NICU_SERIAL_PORT", "");
    if (portName.isEmpty()) {
        qDebug() << "NICU_SERIAL_PORT not set — serial disabled, using DataBridge";
        return false;
    }
    m_serialport->setPortName(portName);
    m_serialport->setBaudRate(QSerialPort::Baud115200);
    m_serialport->setDataBits(QSerialPort::Data8);
    m_serialport->setParity(QSerialPort::NoParity);
    m_serialport->setStopBits(QSerialPort::OneStop);

    if (m_serialport->open(QIODevice::ReadWrite))
    {
        qDebug() << "serial open";
        return true;
    }
    else
        return false;
}

void SerialTool::serialClose()
{
    if (m_serialport->isOpen())
        m_serialport->close();
}
