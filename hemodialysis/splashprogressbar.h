#ifndef SPLASHPROGRESSBAR_H
#define SPLASHPROGRESSBAR_H

#include <QSplashScreen>
#include <QProgressBar>
#include <QPushButton>
#include <QTimerEvent>

class SplashProgressBar : public QSplashScreen
{
    Q_OBJECT
public:
    SplashProgressBar(int time, QProgressBar *progressbar, QPushButton *btn);
    ~SplashProgressBar();
    void generateNumber();
    void updateProgress();

protected:
    void timerEvent(QTimerEvent *event);

private:
    QProgressBar *m_progressbar;
    QList<int> m_numList;
    int m_elapseTime;
    QPushButton *m_btn;
    int m_timer;
};

#endif // SPLASHPROGRESSBAR_H
