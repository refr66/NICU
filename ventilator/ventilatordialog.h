#ifndef VENTILATORDIALOG_H
#define VENTILATORDIALOG_H

#include <QTimer>
#include <QDialog>
#include "common/userdata.h"
#include "common/serialtool.h"
#include "common/dataworker.h"

namespace Ui {
class VentilatorDialog;
}

class VentilatorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VentilatorDialog(QWidget *parent = 0);
    ~VentilatorDialog();
    void showGif();
    void showInfo(QByteArray info);
    bool serialPortInit();
    void alarmLight();

private slots:
    void on_pushButton_clicked();
    void on_lockButton_clicked();
    void updateLight();
    void receiveData();
    void receiveParsedBreath(float tidalVolume, float leakVolume);
    void receiveParsedEmergency();

private:
    Ui::VentilatorDialog *ui;
    SerialTool *m_serial;
    QTimer *m_timer;
    bool m_lock;
    int m_lightState;
};

#endif // VENTILATORDIALOG_H
