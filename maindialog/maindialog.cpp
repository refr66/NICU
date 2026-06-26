#include "maindialog/maindialog.h"
#include "ui_maindialog.h"
#include <QDebug>
#include <QPainter>

MainDialog::MainDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::MainDialog)
{
    ui->setupUi(this);
    setWindowTitle(QString::fromLocal8Bit("重症监护系统"));
    setWindowFlags(Qt::FramelessWindowHint);

    ui->tabWidget->setStyleSheet(
        "QTabBar::tab{background-color: rgb(200, 200, 200);"
        "color:rgb(0,0,0);"
        "font:9pt '微软雅黑';}"
        "QTabBar::tab::selected{background-color:rgb(22,81,115);"
        "color:rgb(255,255,255);"
        "font:10pt '微软雅黑'}");
}

MainDialog::~MainDialog()
{
    delete ui;
}

void MainDialog::on_closeButton_clicked()
{
    close();
}

void MainDialog::on_heartButton_clicked()
{
    ECGTestDialog *ecgDialog = new ECGTestDialog();
    ecgDialog->show();
}

void MainDialog::on_bloodButton_clicked()
{
    HemodialysisDialog *hemoDialog = new HemodialysisDialog();
    hemoDialog->show();
}

void MainDialog::on_pressureButton_clicked()
{
    BloodPressureDialog *bpDialog = new BloodPressureDialog();
    bpDialog->show();
}

void MainDialog::on_breathButton_clicked()
{
    VentilatorDialog *vDialog = new VentilatorDialog();
    vDialog->show();
}

void MainDialog::on_serialButton_clicked()
{
    SerialDialog *serialDialog = new SerialDialog();
    serialDialog->show();
}
