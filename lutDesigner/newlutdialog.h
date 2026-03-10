#ifndef NEWLUTDIALOG_H
#define NEWLUTDIALOG_H

#include <QDialog>
#include <QSpinBox>

namespace Ui {
class NewLutDialog;
}

class NewLutDialog : public QDialog
{
    Q_OBJECT

public:
    explicit NewLutDialog(QWidget *parent = 0);
    ~NewLutDialog();
    int getLutSize();
    QSpinBox *pNewLutSpinBox;

private:
    Ui::NewLutDialog *ui;
};

#endif // NEWLUTDIALOG_H
