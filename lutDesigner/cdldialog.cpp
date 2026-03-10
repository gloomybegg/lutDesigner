#include "cdldialog.h"
#include "ui_cdldialog.h"
#include "mainwindow.h"
#include <cmath>
#include <QDebug>

CdlDialog::CdlDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CdlDialog)
{
    pParent = parent;

    ui->setupUi(this);

    connect(ui->rOffsetSlider, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->rPowerSlider, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->rSlopeSlider, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->gOffsetSlider_2, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->gPowerSlider_2, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->gSlopeSlider_2, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->bOffsetSlider_3, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->bPowerSlider_3, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->bSlopeSlider_3, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));
    connect(ui->saturationSlider, SIGNAL(valueChanged(int)), this, SLOT(handleGuiChanged()));

    connect(&timer, SIGNAL(timeout()), this, SLOT(processNewValues()));

    connect(this, SIGNAL(lutChangedUpdateAllSignal()), &((MainWindow *) pParent)->lutRepScene, SLOT(handleLutChangedUpdateAll()));

    handleLinkedColoursChecked(ui->linkColoursCheckBox->isChecked());

    connect(ui->linkColoursCheckBox, SIGNAL(toggled(bool)), this, SLOT(handleLinkedColoursChecked(bool)));

    // default impossible values for slope
    // don't print a EDL string until these values are valid
    rSlope = -1;
    gSlope = -1;
    bSlope = -1;

    doNotProcessChanges = false;
}

CdlDialog::~CdlDialog()
{
    timer.stop();

    delete ui;
}

void CdlDialog::handleGuiChanged() {
    if (doNotProcessChanges)
        return;

    timer.start(250);
}

void CdlDialog::processNewValues() {
    timer.stop();

    rSlope = (double) ui->rSlopeSpinBox->value() / 50.0;
    rOffset = (double) ui->rOffsetSpinBox->value() / 100.0;
    rPower = (double) ui->rPowerSpinBox->value() / 25.0;

    if (linkedColoursEnabled) {
        gSlope = rSlope;
        bSlope = rSlope;
        gOffset = rOffset;
        bOffset = rOffset;
        gPower = rPower;
        bPower = rPower;

        doNotProcessChanges = true;
        ui->gSlopeSpinBox_2->setValue(ui->rSlopeSpinBox->value());
        ui->bSlopeSpinBox_3->setValue(ui->rSlopeSpinBox->value());
        ui->gOffsetSpinBox_2->setValue(ui->rOffsetSpinBox->value());
        ui->bOffsetSpinBox_3->setValue(ui->rOffsetSpinBox->value());
        ui->gPowerSpinBox_2->setValue(ui->rPowerSpinBox->value());
        ui->bPowerSpinBox_3->setValue(ui->rPowerSpinBox->value());
        doNotProcessChanges = false;
    } else {
        gSlope = (double) ui->gSlopeSpinBox_2->value() / 50.0;
        gOffset = (double) ui->gOffsetSpinBox_2->value() / 100.0;
        gPower = (double) ui->gPowerSpinBox_2->value() / 25.0;
        bSlope = (double) ui->bSlopeSpinBox_3->value() / 50.0;
        bOffset = (double) ui->bOffsetSpinBox_3->value() / 100.0;
        bPower = (double) ui->bPowerSpinBox_3->value() / 25.0;
    }

    saturation = (double) ui->saturationSpinBox->value() / 25.0;
    double bwValue;

    Q_ASSERT(rSlope >= 0);
    Q_ASSERT(rPower >= 0);
    Q_ASSERT(gSlope >= 0);
    Q_ASSERT(gPower >= 0);
    Q_ASSERT(bSlope >= 0);
    Q_ASSERT(bPower >= 0);

    //    qDebug() << "SOP " << dSlope << " " << dOffset << " " << dPower << "\n";

    int lutPosition = ((MainWindow *) pParent)->lutRepScene.lutPosition;
    int carriagePosition = ((MainWindow *) pParent)->lutRepScene.carriagePosition;
    int lutSize = MainWindow::lutTrain.lutSize(carriagePosition, lutPosition);

    TableElement colour;
    double squeezer = (double) (lutSize-1);

    TrainCoordinate tc;
    tc.carriage = carriagePosition;
    tc.position = lutPosition;

    for (tc.red=0; tc.red<lutSize; tc.red++)
        for (tc.green=0; tc.green<lutSize; tc.green++)
            for (tc.blue=0; tc.blue<lutSize; tc.blue++) {
                colour = MainWindow::lutTrain.getTableElement(tc);

                colour.r = (double) tc.red / squeezer;
                colour.r = pow(colour.r*rSlope + rOffset, rPower);
                if (isnan(colour.r))
                    colour.r = 0;

                colour.g = (double) tc.green / squeezer;
                colour.g = pow(colour.g*gSlope + gOffset, gPower);
                if (isnan(colour.g))
                    colour.g = 0;

                colour.b = (double) tc.blue / squeezer;
                colour.b = pow(colour.b*bSlope + bOffset, bPower);
                if (isnan(colour.b))
                    colour.b = 0;

                // weights from the itu 709 spec
                bwValue = (colour.r * 0.2126) + (colour.g * 0.7152) + (colour.b * 0.0722);

                colour.r = bwValue + (saturation * (colour.r - bwValue));
                colour.g = bwValue + (saturation * (colour.g - bwValue));
                colour.b = bwValue + (saturation * (colour.b - bwValue));

                if (colour.r < 0)
                    colour.r = 0;
                if (colour.r > 1)
                    colour.r = 1;
                if (colour.g < 0)
                    colour.g = 0;
                if (colour.g > 1)
                    colour.g = 1;
                if (colour.b < 0)
                    colour.b = 0;
                if (colour.b > 1)
                    colour.b = 1;

                MainWindow::lutTrain.setTableElement(tc, colour);
            }

    QString edlString;
    edlString.sprintf("*ASC_SOP (%.4lf %.4lf %.4lf) (%.4lf %.4lf %.4lf) (%.4lf %.4lf %.4lf) *ASC_SAT %.4lf",
                      rSlope, gSlope, bSlope, rOffset, gOffset, bOffset, rPower, gPower, bPower, saturation);

    ui->SopDescriptionEdit->setText(edlString);
    ((MainWindow *) pParent)->lutRepScene.handleDescriptionChanged(edlString);

    emit lutChangedUpdateAllSignal();
}

void CdlDialog::setValues(QString ascCDLstring) {
    double aRSlope, aGSlope, aBSlope, aROffset, aGOffset, aBOffset, aRPower, aGPower, aBPower, aSaturation;
    string cdlCppString = ascCDLstring.toStdString();
    const char *cdlStr = cdlCppString.c_str();

    if (sscanf(cdlStr, "*ASC_SOP (%lf %lf %lf) (%lf %lf %lf) (%lf %lf %lf) *ASC_SAT %lf", &aRSlope, &aGSlope, &aBSlope,
              &aROffset, &aGOffset, &aBOffset, &aRPower, &aGPower, &aBPower, &aSaturation) != 10) {
        qDebug() << "CdlDialog::setValues could not decode ASC string";
        return;
    }

    if (aRSlope < 0)
        aRSlope = 0;
    if (aRSlope > 2)
        aRSlope = 2;
    if (aROffset < -0.5)
        aROffset = -0.5;
    if (aROffset > 0.5)
        aROffset = 0.5;
    if (aRPower < 0)
        aRPower = 0;
    if (aRPower > 2)
        aRPower = 2;

    if (aGSlope < 0)
        aGSlope = 0;
    if (aGSlope > 2)
        aGSlope = 2;
    if (aGOffset < -0.5)
        aGOffset = -0.5;
    if (aGOffset > 0.5)
        aGOffset = 0.5;
    if (aGPower < 0)
        aGPower = 0;
    if (aGPower > 2)
        aGPower = 2;

    if (aBSlope < 0)
        aBSlope = 0;
    if (aBSlope > 2)
        aBSlope = 2;
    if (aBOffset < -0.5)
        aBOffset = -0.5;
    if (aBOffset > 0.5)
        aBOffset = 0.5;
    if (aBPower < 0)
        aBPower = 0;
    if (aBPower > 2)
        aBPower = 2;


    rSlope = aRSlope;
    gSlope = aGSlope;
    bSlope = aBSlope;

    rOffset = aROffset;
    gOffset = aGOffset;
    bOffset = aBOffset;

    rPower = aRPower;
    gPower = aGPower;
    bPower = aBPower;

    saturation = aSaturation;

    doNotProcessChanges = true;
    ui->rSlopeSpinBox->setValue((int) (rSlope * 50.0));
    ui->rOffsetSpinBox->setValue((int) (rOffset * 100.0));
    ui->rPowerSpinBox->setValue((int) (rPower * 25.0));
    ui->gSlopeSpinBox_2->setValue((int) (gSlope * 50.0));
    ui->gOffsetSpinBox_2->setValue((int) (gOffset * 100.0));
    ui->gPowerSpinBox_2->setValue((int) (gPower * 25.0));
    ui->bSlopeSpinBox_3->setValue((int) (bSlope * 50.0));
    ui->bOffsetSpinBox_3->setValue((int) (bOffset * 100.0));
    ui->bPowerSpinBox_3->setValue((int) (bPower * 25.0));

    ui->saturationSpinBox->setValue((int) (saturation * 25.0));

    doNotProcessChanges = false;
}

void CdlDialog::handleLinkedColoursChecked(bool checked) {
    linkedColoursEnabled = checked;
    ui->gSlopeSlider_2->setEnabled(!checked);
    ui->gOffsetSlider_2->setEnabled(!checked);
    ui->gPowerSlider_2->setEnabled(!checked);
    ui->gSlopeSpinBox_2->setEnabled(!checked);
    ui->gOffsetSpinBox_2->setEnabled(!checked);
    ui->gPowerSpinBox_2->setEnabled(!checked);
    ui->bSlopeSlider_3->setEnabled(!checked);
    ui->bOffsetSlider_3->setEnabled(!checked);
    ui->bPowerSlider_3->setEnabled(!checked);
    ui->bSlopeSpinBox_3->setEnabled(!checked);
    ui->bOffsetSpinBox_3->setEnabled(!checked);
    ui->bPowerSpinBox_3->setEnabled(!checked);
}
