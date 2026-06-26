#include "hemodialysis/hemodialysisdialog.h"
#include "ui_hemodialysisdialog.h"
#include <QDebug>
#include "common/userdata.h"

extern UserData user;

HemodialysisDialog::HemodialysisDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::HemodialysisDialog)
{
    ui->setupUi(this);
    setWindowTitle(QString::fromLocal8Bit("血透仪"));
    setWindowFlags(Qt::FramelessWindowHint);
    ui->name->setText(user.getName());
    ui->age->setText(QString::number(user.getAge()));
    ui->connectDBtn->setEnabled(false);
    ui->connectLBtn->setEnabled(false);
    ui->openBtn->setEnabled(false);
    ui->progressBar1->setValue(0);
    ui->progressBar2->setValue(0);
    ui->progressBar3->setValue(0);
    ui->progressBar4->setValue(0);
    drawRoundProgress();
}

HemodialysisDialog::~HemodialysisDialog()
{
    delete ui;
}

void HemodialysisDialog::on_returnBtn_clicked()
{
    close();
}

void HemodialysisDialog::on_checkBtn_clicked()
{
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateProgressbar()));
    m_timer->start(100);
}

static int percent = 0;
void HemodialysisDialog::updateProgressbar()
{
    if (percent >= 100)
    {
        m_timer->stop();
        return;
    }
    else
        percent += 5;
    ui->myprogressbar->setValue(percent);
}

void HemodialysisDialog::drawRoundProgress()
{
    m_fillBar = new RoundProgressBar(this);
    m_fillBar->setOutColor(QColor(235, 244, 249));
    m_fillBar->setInColor(QColor(175, 209, 224));
    ui->gridLayout->addWidget(m_fillBar, 0, 0);

    m_startBar = new RoundProgressBar(this);
    m_startBar->setOutColor(QColor(249, 220, 220));
    m_startBar->setInColor(QColor(170, 75, 70));
    ui->gridLayout->addWidget(m_startBar, 0, 1);
}

void HemodialysisDialog::on_cleanBtn_clicked()
{
    m_splash = new SplashProgressBar(5000, ui->progressBar1, ui->connectDBtn);
    m_splash->show();
}

void HemodialysisDialog::on_connectDBtn_clicked()
{
    delete m_splash;
    m_splash = new SplashProgressBar(5000, ui->progressBar2, ui->connectLBtn);
    m_splash->show();
}

void HemodialysisDialog::on_connectLBtn_clicked()
{
    delete m_splash;
    m_splash = new SplashProgressBar(5000, ui->progressBar3, ui->openBtn);
    m_splash->show();
}

void HemodialysisDialog::on_openBtn_clicked()
{
    delete m_splash;
    m_splash = new SplashProgressBar(5000, ui->progressBar4, NULL);
    m_splash->show();
}

void HemodialysisDialog::on_fillBtn_clicked()
{
    m_fillBar->setValue(100);
}

void HemodialysisDialog::on_startBtn_clicked()
{
    m_startBar->setValue(100);
}

void HemodialysisDialog::on_emergencyBtn_clicked()
{
    ui->emergencyLabel->setStyleSheet(
        "border-image:url(:/images/danger.png);");
}
