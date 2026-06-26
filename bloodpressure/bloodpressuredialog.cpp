#include "bloodpressure/bloodpressuredialog.h"
#include "ui_bloodpressuredialog.h"
#include "common/userdata.h"
#include <QDateTime>

extern UserData user;

BloodPressureDialog::BloodPressureDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::BloodPressureDialog)
{
    ui->setupUi(this);
    this->setWindowTitle(QString::fromLocal8Bit("血压仪"));
    this->setWindowFlags(Qt::FramelessWindowHint);

    ui->name->setText(user.getName());
    ui->age->setText(QString::number(user.getAge()));

    m_bloodPressure = new BloodPressure(ui->myplot, ui->hbpData,
                                         ui->lbpData, ui->pulseData);
    m_bloodPressure->setParam(1, 60);
    m_bloodPressure->buildPlot();
    initBP();
}

void BloodPressureDialog::initBP()
{
    int length = 60;
    QVector<unsigned char> HBPHistory;
    HBPHistory.reserve(length);
    QVector<unsigned char> LBPHistory;
    LBPHistory.reserve(length);
    QVector<unsigned char> PulseHistory;
    PulseHistory.reserve(length);

    unsigned char value = 0;
    for (int i = 0; i < length; i++)
    {
        value = 120 + rand() % 10;
        HBPHistory.append(value);
        value = 80 + rand() % 5;
        LBPHistory.append(value);
        value = 65 + rand() % 5;
        PulseHistory.append(value);
    }
    m_bloodPressure->drawHistoryData(
        QDateTime::currentMSecsSinceEpoch(),
        HBPHistory, LBPHistory, PulseHistory);
    m_bloodPressure->serialPortInit();
}

BloodPressureDialog::~BloodPressureDialog()
{
    delete ui;
}

void BloodPressureDialog::on_pushButton_clicked()
{
    m_bloodPressure->serialPortClose();
    close();
}
