#include "newlutdialog.h"
#include "ui_newlutdialog.h"

NewLutDialog::NewLutDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::NewLutDialog)
{
    ui->setupUi(this);
    pNewLutSpinBox = ui->lutSizeSpinBox;
}

NewLutDialog::~NewLutDialog()
{
    delete ui;
}

int NewLutDialog::getLutSize() {
    return ui->lutSizeSpinBox->value();
}
