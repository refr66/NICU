#ifndef SERIALDIALOG_H
#define SERIALDIALOG_H

#include <QDialog>
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>

namespace Ui {
class SerialDialog;
}

class SerialDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SerialDialog(QWidget *parent = 0);
    ~SerialDialog();
    bool serialport_init();
    void timerEvent(QTimerEvent *event);

private slots:
    void on_serialControl_clicked();
    void on_heartTestBtn_clicked();
    void on_bloodPressureBtn_clicked();
    void on_breathTestBtn_clicked();
    void on_hurryBtn_clicked();

private:
    Ui::SerialDialog *ui;
    QSerialPort *m_serialport;
    int timeId;
    int timeIdHeart;
    int timeIdBreath;
    int timeIdPressure;
    int state;
};

#endif // SERIALDIALOG_H
