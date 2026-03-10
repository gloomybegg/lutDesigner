/********************************************************************************
** Form generated from reading UI file 'cdldialog.ui'
**
** Created by: Qt User Interface Compiler version 5.5.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CDLDIALOG_H
#define UI_CDLDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CdlDialog
{
public:
    QDialogButtonBox *buttonBox;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_5;
    QLabel *rSlopeLabel;
    QSlider *rSlopeSlider;
    QSpinBox *rSlopeSpinBox;
    QHBoxLayout *horizontalLayout_4;
    QLabel *redOffsetLabel;
    QSlider *rOffsetSlider;
    QSpinBox *rOffsetSpinBox;
    QHBoxLayout *horizontalLayout;
    QLabel *redPowerLabel;
    QSlider *rPowerSlider;
    QSpinBox *rPowerSpinBox;
    QHBoxLayout *horizontalLayout_6;
    QLabel *gSlopeLabel;
    QSlider *gSlopeSlider_2;
    QSpinBox *gSlopeSpinBox_2;
    QHBoxLayout *horizontalLayout_7;
    QLabel *greenOffsetLabel;
    QSlider *gOffsetSlider_2;
    QSpinBox *gOffsetSpinBox_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *greenPowerLabel;
    QSlider *gPowerSlider_2;
    QSpinBox *gPowerSpinBox_2;
    QHBoxLayout *horizontalLayout_8;
    QLabel *bSlopeLabel;
    QSlider *bSlopeSlider_3;
    QSpinBox *bSlopeSpinBox_3;
    QHBoxLayout *horizontalLayout_10;
    QLabel *blueOffsetLabel;
    QSlider *bOffsetSlider_3;
    QSpinBox *bOffsetSpinBox_3;
    QHBoxLayout *horizontalLayout_9;
    QLabel *bluePowerLabel;
    QSlider *bPowerSlider_3;
    QSpinBox *bPowerSpinBox_3;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_3;
    QLabel *SaturationLabel;
    QSlider *saturationSlider;
    QSpinBox *saturationSpinBox;
    QLineEdit *SopDescriptionEdit;
    QCheckBox *linkColoursCheckBox;

    void setupUi(QDialog *CdlDialog)
    {
        if (CdlDialog->objectName().isEmpty())
            CdlDialog->setObjectName(QStringLiteral("CdlDialog"));
        CdlDialog->resize(495, 505);
        buttonBox = new QDialogButtonBox(CdlDialog);
        buttonBox->setObjectName(QStringLiteral("buttonBox"));
        buttonBox->setGeometry(QRect(390, 460, 81, 41));
        buttonBox->setOrientation(Qt::Vertical);
        buttonBox->setStandardButtons(QDialogButtonBox::Ok);
        verticalLayoutWidget = new QWidget(CdlDialog);
        verticalLayoutWidget->setObjectName(QStringLiteral("verticalLayoutWidget"));
        verticalLayoutWidget->setGeometry(QRect(20, 20, 441, 342));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QStringLiteral("horizontalLayout_5"));
        rSlopeLabel = new QLabel(verticalLayoutWidget);
        rSlopeLabel->setObjectName(QStringLiteral("rSlopeLabel"));
        rSlopeLabel->setMargin(3);

        horizontalLayout_5->addWidget(rSlopeLabel);

        rSlopeSlider = new QSlider(verticalLayoutWidget);
        rSlopeSlider->setObjectName(QStringLiteral("rSlopeSlider"));
        rSlopeSlider->setMaximum(100);
        rSlopeSlider->setValue(50);
        rSlopeSlider->setOrientation(Qt::Horizontal);

        horizontalLayout_5->addWidget(rSlopeSlider);

        rSlopeSpinBox = new QSpinBox(verticalLayoutWidget);
        rSlopeSpinBox->setObjectName(QStringLiteral("rSlopeSpinBox"));
        rSlopeSpinBox->setMaximum(100);
        rSlopeSpinBox->setValue(50);

        horizontalLayout_5->addWidget(rSlopeSpinBox);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        redOffsetLabel = new QLabel(verticalLayoutWidget);
        redOffsetLabel->setObjectName(QStringLiteral("redOffsetLabel"));

        horizontalLayout_4->addWidget(redOffsetLabel, 0, Qt::AlignLeft);

        rOffsetSlider = new QSlider(verticalLayoutWidget);
        rOffsetSlider->setObjectName(QStringLiteral("rOffsetSlider"));
        rOffsetSlider->setMinimum(-50);
        rOffsetSlider->setMaximum(50);
        rOffsetSlider->setOrientation(Qt::Horizontal);

        horizontalLayout_4->addWidget(rOffsetSlider);

        rOffsetSpinBox = new QSpinBox(verticalLayoutWidget);
        rOffsetSpinBox->setObjectName(QStringLiteral("rOffsetSpinBox"));
        rOffsetSpinBox->setMinimum(-50);
        rOffsetSpinBox->setMaximum(50);

        horizontalLayout_4->addWidget(rOffsetSpinBox);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        redPowerLabel = new QLabel(verticalLayoutWidget);
        redPowerLabel->setObjectName(QStringLiteral("redPowerLabel"));

        horizontalLayout->addWidget(redPowerLabel);

        rPowerSlider = new QSlider(verticalLayoutWidget);
        rPowerSlider->setObjectName(QStringLiteral("rPowerSlider"));
        rPowerSlider->setMaximum(100);
        rPowerSlider->setValue(25);
        rPowerSlider->setOrientation(Qt::Horizontal);

        horizontalLayout->addWidget(rPowerSlider);

        rPowerSpinBox = new QSpinBox(verticalLayoutWidget);
        rPowerSpinBox->setObjectName(QStringLiteral("rPowerSpinBox"));
        rPowerSpinBox->setMaximum(100);
        rPowerSpinBox->setValue(25);

        horizontalLayout->addWidget(rPowerSpinBox);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QStringLiteral("horizontalLayout_6"));
        gSlopeLabel = new QLabel(verticalLayoutWidget);
        gSlopeLabel->setObjectName(QStringLiteral("gSlopeLabel"));
        gSlopeLabel->setMargin(3);

        horizontalLayout_6->addWidget(gSlopeLabel);

        gSlopeSlider_2 = new QSlider(verticalLayoutWidget);
        gSlopeSlider_2->setObjectName(QStringLiteral("gSlopeSlider_2"));
        gSlopeSlider_2->setMaximum(100);
        gSlopeSlider_2->setValue(50);
        gSlopeSlider_2->setOrientation(Qt::Horizontal);

        horizontalLayout_6->addWidget(gSlopeSlider_2);

        gSlopeSpinBox_2 = new QSpinBox(verticalLayoutWidget);
        gSlopeSpinBox_2->setObjectName(QStringLiteral("gSlopeSpinBox_2"));
        gSlopeSpinBox_2->setMaximum(100);
        gSlopeSpinBox_2->setValue(50);

        horizontalLayout_6->addWidget(gSlopeSpinBox_2);


        verticalLayout->addLayout(horizontalLayout_6);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QStringLiteral("horizontalLayout_7"));
        greenOffsetLabel = new QLabel(verticalLayoutWidget);
        greenOffsetLabel->setObjectName(QStringLiteral("greenOffsetLabel"));

        horizontalLayout_7->addWidget(greenOffsetLabel);

        gOffsetSlider_2 = new QSlider(verticalLayoutWidget);
        gOffsetSlider_2->setObjectName(QStringLiteral("gOffsetSlider_2"));
        gOffsetSlider_2->setMinimum(-50);
        gOffsetSlider_2->setMaximum(50);
        gOffsetSlider_2->setOrientation(Qt::Horizontal);

        horizontalLayout_7->addWidget(gOffsetSlider_2);

        gOffsetSpinBox_2 = new QSpinBox(verticalLayoutWidget);
        gOffsetSpinBox_2->setObjectName(QStringLiteral("gOffsetSpinBox_2"));
        gOffsetSpinBox_2->setMinimum(-50);
        gOffsetSpinBox_2->setMaximum(50);

        horizontalLayout_7->addWidget(gOffsetSpinBox_2);


        verticalLayout->addLayout(horizontalLayout_7);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        greenPowerLabel = new QLabel(verticalLayoutWidget);
        greenPowerLabel->setObjectName(QStringLiteral("greenPowerLabel"));

        horizontalLayout_2->addWidget(greenPowerLabel);

        gPowerSlider_2 = new QSlider(verticalLayoutWidget);
        gPowerSlider_2->setObjectName(QStringLiteral("gPowerSlider_2"));
        gPowerSlider_2->setMaximum(100);
        gPowerSlider_2->setValue(25);
        gPowerSlider_2->setOrientation(Qt::Horizontal);

        horizontalLayout_2->addWidget(gPowerSlider_2);

        gPowerSpinBox_2 = new QSpinBox(verticalLayoutWidget);
        gPowerSpinBox_2->setObjectName(QStringLiteral("gPowerSpinBox_2"));
        gPowerSpinBox_2->setMaximum(100);
        gPowerSpinBox_2->setValue(25);

        horizontalLayout_2->addWidget(gPowerSpinBox_2);


        verticalLayout->addLayout(horizontalLayout_2);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QStringLiteral("horizontalLayout_8"));
        bSlopeLabel = new QLabel(verticalLayoutWidget);
        bSlopeLabel->setObjectName(QStringLiteral("bSlopeLabel"));
        bSlopeLabel->setMargin(3);

        horizontalLayout_8->addWidget(bSlopeLabel);

        bSlopeSlider_3 = new QSlider(verticalLayoutWidget);
        bSlopeSlider_3->setObjectName(QStringLiteral("bSlopeSlider_3"));
        bSlopeSlider_3->setMaximum(100);
        bSlopeSlider_3->setValue(50);
        bSlopeSlider_3->setOrientation(Qt::Horizontal);

        horizontalLayout_8->addWidget(bSlopeSlider_3);

        bSlopeSpinBox_3 = new QSpinBox(verticalLayoutWidget);
        bSlopeSpinBox_3->setObjectName(QStringLiteral("bSlopeSpinBox_3"));
        bSlopeSpinBox_3->setMaximum(100);
        bSlopeSpinBox_3->setValue(50);

        horizontalLayout_8->addWidget(bSlopeSpinBox_3);


        verticalLayout->addLayout(horizontalLayout_8);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QStringLiteral("horizontalLayout_10"));
        blueOffsetLabel = new QLabel(verticalLayoutWidget);
        blueOffsetLabel->setObjectName(QStringLiteral("blueOffsetLabel"));

        horizontalLayout_10->addWidget(blueOffsetLabel);

        bOffsetSlider_3 = new QSlider(verticalLayoutWidget);
        bOffsetSlider_3->setObjectName(QStringLiteral("bOffsetSlider_3"));
        bOffsetSlider_3->setMinimum(-50);
        bOffsetSlider_3->setMaximum(50);
        bOffsetSlider_3->setOrientation(Qt::Horizontal);

        horizontalLayout_10->addWidget(bOffsetSlider_3);

        bOffsetSpinBox_3 = new QSpinBox(verticalLayoutWidget);
        bOffsetSpinBox_3->setObjectName(QStringLiteral("bOffsetSpinBox_3"));
        bOffsetSpinBox_3->setMinimum(-50);
        bOffsetSpinBox_3->setMaximum(50);

        horizontalLayout_10->addWidget(bOffsetSpinBox_3);


        verticalLayout->addLayout(horizontalLayout_10);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QStringLiteral("horizontalLayout_9"));
        bluePowerLabel = new QLabel(verticalLayoutWidget);
        bluePowerLabel->setObjectName(QStringLiteral("bluePowerLabel"));

        horizontalLayout_9->addWidget(bluePowerLabel);

        bPowerSlider_3 = new QSlider(verticalLayoutWidget);
        bPowerSlider_3->setObjectName(QStringLiteral("bPowerSlider_3"));
        bPowerSlider_3->setMaximum(100);
        bPowerSlider_3->setValue(25);
        bPowerSlider_3->setOrientation(Qt::Horizontal);

        horizontalLayout_9->addWidget(bPowerSlider_3);

        bPowerSpinBox_3 = new QSpinBox(verticalLayoutWidget);
        bPowerSpinBox_3->setObjectName(QStringLiteral("bPowerSpinBox_3"));
        bPowerSpinBox_3->setMaximum(100);
        bPowerSpinBox_3->setValue(25);

        horizontalLayout_9->addWidget(bPowerSpinBox_3);


        verticalLayout->addLayout(horizontalLayout_9);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        SaturationLabel = new QLabel(verticalLayoutWidget);
        SaturationLabel->setObjectName(QStringLiteral("SaturationLabel"));

        horizontalLayout_3->addWidget(SaturationLabel, 0, Qt::AlignLeft);

        saturationSlider = new QSlider(verticalLayoutWidget);
        saturationSlider->setObjectName(QStringLiteral("saturationSlider"));
        saturationSlider->setMaximum(100);
        saturationSlider->setValue(25);
        saturationSlider->setOrientation(Qt::Horizontal);

        horizontalLayout_3->addWidget(saturationSlider);

        saturationSpinBox = new QSpinBox(verticalLayoutWidget);
        saturationSpinBox->setObjectName(QStringLiteral("saturationSpinBox"));
        saturationSpinBox->setMaximum(100);
        saturationSpinBox->setValue(25);

        horizontalLayout_3->addWidget(saturationSpinBox);


        verticalLayout->addLayout(horizontalLayout_3);

        SopDescriptionEdit = new QLineEdit(CdlDialog);
        SopDescriptionEdit->setObjectName(QStringLiteral("SopDescriptionEdit"));
        SopDescriptionEdit->setGeometry(QRect(20, 410, 451, 25));
        SopDescriptionEdit->setReadOnly(true);
        linkColoursCheckBox = new QCheckBox(CdlDialog);
        linkColoursCheckBox->setObjectName(QStringLiteral("linkColoursCheckBox"));
        linkColoursCheckBox->setGeometry(QRect(20, 370, 101, 23));
        QWidget::setTabOrder(rSlopeSlider, rOffsetSlider);
        QWidget::setTabOrder(rOffsetSlider, rPowerSlider);
        QWidget::setTabOrder(rPowerSlider, saturationSlider);
        QWidget::setTabOrder(saturationSlider, rSlopeSpinBox);
        QWidget::setTabOrder(rSlopeSpinBox, rOffsetSpinBox);
        QWidget::setTabOrder(rOffsetSpinBox, rPowerSpinBox);
        QWidget::setTabOrder(rPowerSpinBox, saturationSpinBox);
        QWidget::setTabOrder(saturationSpinBox, SopDescriptionEdit);

        retranslateUi(CdlDialog);
        QObject::connect(buttonBox, SIGNAL(rejected()), CdlDialog, SLOT(reject()));
        QObject::connect(rSlopeSlider, SIGNAL(valueChanged(int)), rSlopeSpinBox, SLOT(setValue(int)));
        QObject::connect(buttonBox, SIGNAL(accepted()), CdlDialog, SLOT(accept()));
        QObject::connect(rPowerSlider, SIGNAL(valueChanged(int)), rPowerSpinBox, SLOT(setValue(int)));
        QObject::connect(rOffsetSlider, SIGNAL(valueChanged(int)), rOffsetSpinBox, SLOT(setValue(int)));
        QObject::connect(saturationSlider, SIGNAL(valueChanged(int)), saturationSpinBox, SLOT(setValue(int)));
        QObject::connect(rSlopeSpinBox, SIGNAL(valueChanged(int)), rSlopeSlider, SLOT(setValue(int)));
        QObject::connect(rOffsetSpinBox, SIGNAL(valueChanged(int)), rOffsetSlider, SLOT(setValue(int)));
        QObject::connect(rPowerSpinBox, SIGNAL(valueChanged(int)), rPowerSlider, SLOT(setValue(int)));
        QObject::connect(saturationSpinBox, SIGNAL(valueChanged(int)), saturationSlider, SLOT(setValue(int)));
        QObject::connect(gPowerSpinBox_2, SIGNAL(valueChanged(int)), gPowerSlider_2, SLOT(setValue(int)));
        QObject::connect(gPowerSlider_2, SIGNAL(valueChanged(int)), gPowerSpinBox_2, SLOT(setValue(int)));
        QObject::connect(gSlopeSlider_2, SIGNAL(valueChanged(int)), gSlopeSpinBox_2, SLOT(setValue(int)));
        QObject::connect(gSlopeSpinBox_2, SIGNAL(valueChanged(int)), gSlopeSlider_2, SLOT(setValue(int)));
        QObject::connect(gOffsetSlider_2, SIGNAL(valueChanged(int)), gOffsetSpinBox_2, SLOT(setValue(int)));
        QObject::connect(gOffsetSpinBox_2, SIGNAL(valueChanged(int)), gOffsetSlider_2, SLOT(setValue(int)));
        QObject::connect(bSlopeSlider_3, SIGNAL(valueChanged(int)), bSlopeSpinBox_3, SLOT(setValue(int)));
        QObject::connect(bSlopeSpinBox_3, SIGNAL(valueChanged(int)), bSlopeSlider_3, SLOT(setValue(int)));
        QObject::connect(bOffsetSlider_3, SIGNAL(valueChanged(int)), bOffsetSpinBox_3, SLOT(setValue(int)));
        QObject::connect(bOffsetSpinBox_3, SIGNAL(valueChanged(int)), bOffsetSlider_3, SLOT(setValue(int)));
        QObject::connect(bPowerSlider_3, SIGNAL(valueChanged(int)), bPowerSpinBox_3, SLOT(setValue(int)));
        QObject::connect(bPowerSpinBox_3, SIGNAL(valueChanged(int)), bPowerSlider_3, SLOT(setValue(int)));

        QMetaObject::connectSlotsByName(CdlDialog);
    } // setupUi

    void retranslateUi(QDialog *CdlDialog)
    {
        CdlDialog->setWindowTitle(QApplication::translate("CdlDialog", "CDL", 0));
        rSlopeLabel->setText(QApplication::translate("CdlDialog", "Red Slope", 0));
        redOffsetLabel->setText(QApplication::translate("CdlDialog", "Red Offset", 0));
        redPowerLabel->setText(QApplication::translate("CdlDialog", "Red Power", 0));
        gSlopeLabel->setText(QApplication::translate("CdlDialog", "Green Slope", 0));
        greenOffsetLabel->setText(QApplication::translate("CdlDialog", "Green Offset", 0));
        greenPowerLabel->setText(QApplication::translate("CdlDialog", "Green Power", 0));
        bSlopeLabel->setText(QApplication::translate("CdlDialog", "Blue Slope", 0));
        blueOffsetLabel->setText(QApplication::translate("CdlDialog", "Blue Offset", 0));
        bluePowerLabel->setText(QApplication::translate("CdlDialog", "Blue Power", 0));
        SaturationLabel->setText(QApplication::translate("CdlDialog", "Saturation", 0));
        linkColoursCheckBox->setText(QApplication::translate("CdlDialog", "Link Colours", 0));
    } // retranslateUi

};

namespace Ui {
    class CdlDialog: public Ui_CdlDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CDLDIALOG_H
