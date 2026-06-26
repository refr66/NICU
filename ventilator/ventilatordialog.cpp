#include "ventilator/ventilatordialog.h"
#include "ui_ventilatordialog.h"
#include <QTimer>
#include <QMovie>
#include "common/dataworker.h"

extern UserData user;

VentilatorDialog::VentilatorDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::VentilatorDialog)
{
    ui->setupUi(this);
    setWindowTitle(QString::fromLocal8Bit("呼吸机"));
    setWindowFlags(Qt::FramelessWindowHint);
    ui->name->setText(user.getName());
    ui->age->setText(QString::number(user.getAge()));
    m_lock = true;
    showGif();
    serialPortInit();
    connect(g_worker, &DataWorker::parsedBreathReady, this, &VentilatorDialog::receiveParsedBreath);
    connect(g_worker, &DataWorker::emergencyAlert, this, &VentilatorDialog::receiveParsedEmergency);
    alarmLight();
}

VentilatorDialog::~VentilatorDialog()
{
    delete ui;
}

void VentilatorDialog::alarmLight()
{
    ui->light->setBackGroundColor(QColor(23, 186, 154));
    m_lightState = 0;
    m_timer = new QTimer();
    m_timer->setInterval(1000);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateLight()));
    m_timer->start();
}

void VentilatorDialog::on_pushButton_clicked()
{
    m_timer->stop();
    m_serial->serialClose();
    close();
}

bool VentilatorDialog::serialPortInit()
{
    m_serial = new SerialTool();
    m_serial->m_serialport = new QSerialPort();
    connect(m_serial->m_serialport, SIGNAL(readyRead()), this, SLOT(receiveData()));
    m_serial->serialOpen();
    return true;
}

void VentilatorDialog::receiveData()
{
    QByteArray message;
    message.append(m_serial->m_serialport->readAll());
    if (message.at(0) == 'e')
    {
        m_lightState = 2;
    }
    else
    {
        showInfo(message);
    }
    message.clear();
}

void VentilatorDialog::on_lockButton_clicked()
{
    if (m_lock)
    {
        ui->lockButton->setStyleSheet(
            "border-image:url(:/images/unlock.png);");
        m_lock = false;
    }
    else
    {
        ui->lockButton->setStyleSheet(
            "border-image:url(:/images/lock.png)");
        m_lock = true;
    }
}

void VentilatorDialog::showInfo(QByteArray info)
{
    QList<QByteArray> data = info.split(',');
    ui->wetvalue->setText(data.at(0));
    ui->leakvalue->setText(data.at(1));
}

void VentilatorDialog::updateLight()
{
    if (m_lightState == 0)
    {
        ui->light->setGreenLight();
        m_lightState = 1;
    }
    else if (m_lightState == 1)
    {
        ui->light->setYellowLight();
        m_lightState = 0;
    }
    else if (m_lightState == 2)
    {
        ui->light->setRedLight();
        m_lightState = 3;
    }
    else if (m_lightState == 3)
    {
        ui->light->setOrangeLight();
        m_lightState = 2;
    }
}

void VentilatorDialog::showGif()
{
    QMovie *movie = new QMovie(":/images/breathgif.gif");
    ui->giflabel->setMovie(movie);
    movie->start();
}

void VentilatorDialog::receiveParsedBreath(float tidalVolume, float leakVolume)
{
    ui->wetvalue->setText(QString::number(tidalVolume, 'f', 1));
    ui->leakvalue->setText(QString::number(leakVolume, 'f', 1));
}

void VentilatorDialog::receiveParsedEmergency()
{
    m_lightState = 2;
}

