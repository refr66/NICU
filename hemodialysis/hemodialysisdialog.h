#ifndef HEMODIALYSISDIALOG_H
#define HEMODIALYSISDIALOG_H

#include <QDialog>
#include <QTimer>
#include "hemodialysis/myprogressbar.h"
#include "hemodialysis/splashprogressbar.h"
#include "hemodialysis/roundprogressbar.h"

namespace Ui {
class HemodialysisDialog;
}

class HemodialysisDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HemodialysisDialog(QWidget *parent = 0);
    ~HemodialysisDialog();
    void drawRoundProgress();

private slots:
    void on_returnBtn_clicked();
    void on_checkBtn_clicked();
    void updateProgressbar();
    void on_cleanBtn_clicked();
    void on_connectDBtn_clicked();
    void on_connectLBtn_clicked();
    void on_openBtn_clicked();
    void on_fillBtn_clicked();
    void on_startBtn_clicked();
    void on_emergencyBtn_clicked();

private:
    Ui::HemodialysisDialog *ui;
    QTimer *m_timer;
    SplashProgressBar *m_splash;
    RoundProgressBar *m_fillBar;
    RoundProgressBar *m_startBar;
};

#endif // HEMODIALYSISDIALOG_H
