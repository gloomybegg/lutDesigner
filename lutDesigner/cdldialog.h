#ifndef CDLDIALOG_H
#define CDLDIALOG_H

#include <QDialog>
#include <QTimer>

namespace Ui {
class CdlDialog;
}

class CdlDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CdlDialog(QWidget *parent = 0);
    ~CdlDialog();
    bool linkedColoursEnabled;
    void setValues(QString ascCDLstring);

private:
    Ui::CdlDialog *ui;
    QTimer timer;
    QWidget *pParent;
    double rSlope, rOffset, rPower, gSlope, gOffset, gPower, bSlope, bOffset, bPower, saturation;
    bool doNotProcessChanges;

signals:
    void lutChangedUpdateAllSignal();

private slots:
    void handleGuiChanged();
    void processNewValues();
    void handleLinkedColoursChecked(bool checked);
};

#endif // CDLDIALOG_H
