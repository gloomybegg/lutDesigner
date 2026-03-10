/********************************************************************************
** Form generated from reading UI file 'newlutdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.5.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_NEWLUTDIALOG_H
#define UI_NEWLUTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_NewLutDialog
{
public:
    QDialogButtonBox *buttonBox;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpinBox *lutSizeSpinBox;

    void setupUi(QDialog *NewLutDialog)
    {
        if (NewLutDialog->objectName().isEmpty())
            NewLutDialog->setObjectName(QStringLiteral("NewLutDialog"));
        NewLutDialog->resize(408, 142);
        buttonBox = new QDialogButtonBox(NewLutDialog);
        buttonBox->setObjectName(QStringLiteral("buttonBox"));
        buttonBox->setGeometry(QRect(40, 90, 341, 32));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);
        widget = new QWidget(NewLutDialog);
        widget->setObjectName(QStringLiteral("widget"));
        widget->setGeometry(QRect(60, 30, 161, 28));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(widget);
        label->setObjectName(QStringLiteral("label"));

        horizontalLayout->addWidget(label);

        lutSizeSpinBox = new QSpinBox(widget);
        lutSizeSpinBox->setObjectName(QStringLiteral("lutSizeSpinBox"));
        lutSizeSpinBox->setToolTipDuration(-2);
        lutSizeSpinBox->setMinimum(2);
        lutSizeSpinBox->setValue(2);

        horizontalLayout->addWidget(lutSizeSpinBox);


        retranslateUi(NewLutDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), NewLutDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), NewLutDialog, SLOT(reject()));

        QMetaObject::connectSlotsByName(NewLutDialog);
    } // setupUi

    void retranslateUi(QDialog *NewLutDialog)
    {
        NewLutDialog->setWindowTitle(QApplication::translate("NewLutDialog", "Dialog", 0));
        label->setText(QApplication::translate("NewLutDialog", "Size", 0));
    } // retranslateUi

};

namespace Ui {
    class NewLutDialog: public Ui_NewLutDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_NEWLUTDIALOG_H
