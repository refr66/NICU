#ifndef ECGTESTDIALOG_H
#define ECGTESTDIALOG_H

#include <QDialog>
#include <QJsonArray>
#include <QList>
#include "ecg/heartdata.h"
#include "common/dataworker.h"

#include "common/serialtool.h"

namespace Ui {
class ECGTestDialog;
}

class ECGTestDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ECGTestDialog(QWidget *parent = 0);
    ~ECGTestDialog();
    void ReadECGFile(QString fileName);
    void getHistoryData();
    void paintEvent(QPaintEvent *event);
    void drawECGGrid(QPainter &painter, int width, int height);
    void drawHisECGWave(QPainter &painter, int width, int height, double dots);
    bool serialPortInit();
    void updateECGWave(QPainter &painter, int width, int height, double dots);

private slots:
    void on_pushButton_clicked();
    void receiveData();
    void receiveParsedECG(const QVector<int> &channelValues);

private:
    Ui::ECGTestDialog *ui;
    QJsonArray m_dataArrs;
    HeartData *m_channelData[12];
    SerialTool *m_serial;
    QList<QByteArray> m_newdata;
    bool m_serialflag;
};

#endif // ECGTESTDIALOG_H
