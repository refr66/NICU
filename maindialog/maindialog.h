#ifndef MAINDIALOG_H
#define MAINDIALOG_H

#include <QDialog>
#include "ecg/ecgtestdialog.h"
#include "hemodialysis/hemodialysisdialog.h"
#include "bloodpressure/bloodpressuredialog.h"
#include "ventilator/ventilatordialog.h"
#include "serial/serialdialog.h"

namespace Ui {
class MainDialog;
}

class MainDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MainDialog(QWidget *parent = 0);
    ~MainDialog();

private slots:
    void on_closeButton_clicked();
    void on_heartButton_clicked();
    void on_bloodButton_clicked();
    void on_pressureButton_clicked();
    void on_breathButton_clicked();
    void on_serialButton_clicked();

private:
    Ui::MainDialog *ui;
};

#endif // MAINDIALOG_H
