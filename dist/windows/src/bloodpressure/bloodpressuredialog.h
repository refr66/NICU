#ifndef BLOODPRESSUREDIALOG_H
#define BLOODPRESSUREDIALOG_H

#include <QDialog>
#include "bloodpressure/bloodpressure.h"

namespace Ui {
class BloodPressureDialog;
}

class BloodPressureDialog : public QDialog
{
    Q_OBJECT

public:
    explicit BloodPressureDialog(QWidget *parent = 0);
    ~BloodPressureDialog();
    void initBP();

private slots:
    void on_pushButton_clicked();

private:
    Ui::BloodPressureDialog *ui;
    BloodPressure *m_bloodPressure;
};

#endif // BLOODPRESSUREDIALOG_H
