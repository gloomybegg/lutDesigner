/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.5.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <pictureview.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionExit;
    QAction *actionLoad_Image;
    QAction *actionLoad_LUT;
    QAction *actionSave_LUT;
    QAction *actionExport_CUBE;
    QAction *actionLoad_Pre_Lut;
    QAction *actionDisplay_Pre_Lut;
    QAction *actionLoad_Post_Lut;
    QAction *actionDisplay_Post_Lut;
    QAction *actionInclude_preLut;
    QAction *actionCDL_Window;
    QAction *actionSwap_Carriage;
    QAction *actionSwap_Lut;
    QAction *actionNew_Lut;
    QAction *actionCheckered_Selection;
    QAction *actionSave_As;
    QAction *actionExport_ACV;
    QWidget *centralWidget;
    QHBoxLayout *horizontalLayout_5;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_6;
    QToolButton *addCarriageButton;
    QToolButton *subCarriageButton;
    QLabel *label_3;
    QSpinBox *carriageSpinBox_2;
    QHBoxLayout *horizontalLayout_4;
    QToolButton *addLutButton;
    QToolButton *subLutButton;
    QLabel *label;
    QSpinBox *lutSpinBox;
    QHBoxLayout *horizontalLayout_3;
    QCheckBox *lockLutCheckBox;
    QCheckBox *enabledLutCeckBox;
    QLineEdit *lutDescription;
    QHBoxLayout *horizontalLayout_7;
    QToolButton *downToolButton;
    QToolButton *upToolButton;
    QSlider *lutDepthSlider_2;
    QGraphicsView *lutView_2;
    QHBoxLayout *horizontalLayout_2;
    QToolButton *equalValueButton;
    QToolButton *equalSatButton;
    QToolButton *allButton;
    QToolButton *resetButton;
    QGraphicsView *graphView_2;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout;
    QLabel *selectedColour;
    QLabel *selectedColourViaLut;
    QLabel *drawDataDisplay;
    QLabel *colourPercentages;
    QPushButton *noLutButton;
    QPushButton *prevPictureButton;
    QPushButton *nextPictureButton;
    QPushButton *pictureCloseButton;
    PictureView *imageView_2;
    QHBoxLayout *horizontalLayout_8;
    QRadioButton *SatRadioButton;
    QRadioButton *pushMiddleRadioButton;
    QRadioButton *colourRadioButton;
    QRadioButton *brightnessRadioButton;
    QRadioButton *ShoveRadioButton;
    QPushButton *inkButton;
    QLabel *redWarningLabel;
    QLabel *greenWarningLabel;
    QLabel *blueWarningLabel;
    QGraphicsView *waveformView_2;
    QMenuBar *menuBar;
    QMenu *menuLut_Designer;
    QMenu *menuLut;
    QMenu *menuEdit;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QStringLiteral("MainWindow"));
        MainWindow->resize(902, 524);
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName(QStringLiteral("actionExit"));
        actionLoad_Image = new QAction(MainWindow);
        actionLoad_Image->setObjectName(QStringLiteral("actionLoad_Image"));
        actionLoad_LUT = new QAction(MainWindow);
        actionLoad_LUT->setObjectName(QStringLiteral("actionLoad_LUT"));
        actionSave_LUT = new QAction(MainWindow);
        actionSave_LUT->setObjectName(QStringLiteral("actionSave_LUT"));
        actionExport_CUBE = new QAction(MainWindow);
        actionExport_CUBE->setObjectName(QStringLiteral("actionExport_CUBE"));
        actionLoad_Pre_Lut = new QAction(MainWindow);
        actionLoad_Pre_Lut->setObjectName(QStringLiteral("actionLoad_Pre_Lut"));
        actionDisplay_Pre_Lut = new QAction(MainWindow);
        actionDisplay_Pre_Lut->setObjectName(QStringLiteral("actionDisplay_Pre_Lut"));
        actionDisplay_Pre_Lut->setCheckable(true);
        actionLoad_Post_Lut = new QAction(MainWindow);
        actionLoad_Post_Lut->setObjectName(QStringLiteral("actionLoad_Post_Lut"));
        actionDisplay_Post_Lut = new QAction(MainWindow);
        actionDisplay_Post_Lut->setObjectName(QStringLiteral("actionDisplay_Post_Lut"));
        actionDisplay_Post_Lut->setCheckable(true);
        actionInclude_preLut = new QAction(MainWindow);
        actionInclude_preLut->setObjectName(QStringLiteral("actionInclude_preLut"));
        actionInclude_preLut->setCheckable(true);
        actionCDL_Window = new QAction(MainWindow);
        actionCDL_Window->setObjectName(QStringLiteral("actionCDL_Window"));
        actionSwap_Carriage = new QAction(MainWindow);
        actionSwap_Carriage->setObjectName(QStringLiteral("actionSwap_Carriage"));
        actionSwap_Lut = new QAction(MainWindow);
        actionSwap_Lut->setObjectName(QStringLiteral("actionSwap_Lut"));
        actionNew_Lut = new QAction(MainWindow);
        actionNew_Lut->setObjectName(QStringLiteral("actionNew_Lut"));
        actionCheckered_Selection = new QAction(MainWindow);
        actionCheckered_Selection->setObjectName(QStringLiteral("actionCheckered_Selection"));
        actionSave_As = new QAction(MainWindow);
        actionSave_As->setObjectName(QStringLiteral("actionSave_As"));
        actionExport_ACV = new QAction(MainWindow);
        actionExport_ACV->setObjectName(QStringLiteral("actionExport_ACV"));
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QStringLiteral("centralWidget"));
        horizontalLayout_5 = new QHBoxLayout(centralWidget);
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_5->setObjectName(QStringLiteral("horizontalLayout_5"));
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setObjectName(QStringLiteral("verticalLayout_3"));
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QStringLiteral("horizontalLayout_6"));
        addCarriageButton = new QToolButton(centralWidget);
        addCarriageButton->setObjectName(QStringLiteral("addCarriageButton"));

        horizontalLayout_6->addWidget(addCarriageButton);

        subCarriageButton = new QToolButton(centralWidget);
        subCarriageButton->setObjectName(QStringLiteral("subCarriageButton"));

        horizontalLayout_6->addWidget(subCarriageButton);

        label_3 = new QLabel(centralWidget);
        label_3->setObjectName(QStringLiteral("label_3"));
        label_3->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout_6->addWidget(label_3);

        carriageSpinBox_2 = new QSpinBox(centralWidget);
        carriageSpinBox_2->setObjectName(QStringLiteral("carriageSpinBox_2"));

        horizontalLayout_6->addWidget(carriageSpinBox_2);

        horizontalLayout_6->setStretch(2, 2);
        horizontalLayout_6->setStretch(3, 1);

        verticalLayout_3->addLayout(horizontalLayout_6);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QStringLiteral("horizontalLayout_4"));
        addLutButton = new QToolButton(centralWidget);
        addLutButton->setObjectName(QStringLiteral("addLutButton"));

        horizontalLayout_4->addWidget(addLutButton);

        subLutButton = new QToolButton(centralWidget);
        subLutButton->setObjectName(QStringLiteral("subLutButton"));

        horizontalLayout_4->addWidget(subLutButton);

        label = new QLabel(centralWidget);
        label->setObjectName(QStringLiteral("label"));
        label->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout_4->addWidget(label);

        lutSpinBox = new QSpinBox(centralWidget);
        lutSpinBox->setObjectName(QStringLiteral("lutSpinBox"));

        horizontalLayout_4->addWidget(lutSpinBox);


        verticalLayout_3->addLayout(horizontalLayout_4);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QStringLiteral("horizontalLayout_3"));
        lockLutCheckBox = new QCheckBox(centralWidget);
        lockLutCheckBox->setObjectName(QStringLiteral("lockLutCheckBox"));

        horizontalLayout_3->addWidget(lockLutCheckBox);

        enabledLutCeckBox = new QCheckBox(centralWidget);
        enabledLutCeckBox->setObjectName(QStringLiteral("enabledLutCeckBox"));

        horizontalLayout_3->addWidget(enabledLutCeckBox);


        verticalLayout_3->addLayout(horizontalLayout_3);

        lutDescription = new QLineEdit(centralWidget);
        lutDescription->setObjectName(QStringLiteral("lutDescription"));

        verticalLayout_3->addWidget(lutDescription);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName(QStringLiteral("horizontalLayout_7"));
        downToolButton = new QToolButton(centralWidget);
        downToolButton->setObjectName(QStringLiteral("downToolButton"));

        horizontalLayout_7->addWidget(downToolButton);

        upToolButton = new QToolButton(centralWidget);
        upToolButton->setObjectName(QStringLiteral("upToolButton"));

        horizontalLayout_7->addWidget(upToolButton);

        lutDepthSlider_2 = new QSlider(centralWidget);
        lutDepthSlider_2->setObjectName(QStringLiteral("lutDepthSlider_2"));
        lutDepthSlider_2->setOrientation(Qt::Horizontal);

        horizontalLayout_7->addWidget(lutDepthSlider_2);


        verticalLayout_3->addLayout(horizontalLayout_7);

        lutView_2 = new QGraphicsView(centralWidget);
        lutView_2->setObjectName(QStringLiteral("lutView_2"));

        verticalLayout_3->addWidget(lutView_2);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        equalValueButton = new QToolButton(centralWidget);
        equalValueButton->setObjectName(QStringLiteral("equalValueButton"));

        horizontalLayout_2->addWidget(equalValueButton);

        equalSatButton = new QToolButton(centralWidget);
        equalSatButton->setObjectName(QStringLiteral("equalSatButton"));

        horizontalLayout_2->addWidget(equalSatButton);

        allButton = new QToolButton(centralWidget);
        allButton->setObjectName(QStringLiteral("allButton"));

        horizontalLayout_2->addWidget(allButton);

        resetButton = new QToolButton(centralWidget);
        resetButton->setObjectName(QStringLiteral("resetButton"));

        horizontalLayout_2->addWidget(resetButton);


        verticalLayout_3->addLayout(horizontalLayout_2);

        graphView_2 = new QGraphicsView(centralWidget);
        graphView_2->setObjectName(QStringLiteral("graphView_2"));
        QPalette palette;
        QBrush brush(QColor(255, 255, 255, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
        QBrush brush1(QColor(0, 0, 0, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush1);
        palette.setBrush(QPalette::Active, QPalette::Light, brush1);
        palette.setBrush(QPalette::Active, QPalette::Midlight, brush1);
        palette.setBrush(QPalette::Active, QPalette::Dark, brush1);
        palette.setBrush(QPalette::Active, QPalette::Mid, brush1);
        palette.setBrush(QPalette::Active, QPalette::Text, brush);
        palette.setBrush(QPalette::Active, QPalette::BrightText, brush);
        palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Active, QPalette::Base, brush1);
        palette.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette.setBrush(QPalette::Active, QPalette::Shadow, brush1);
        palette.setBrush(QPalette::Active, QPalette::AlternateBase, brush1);
        QBrush brush2(QColor(255, 255, 220, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::ToolTipBase, brush2);
        palette.setBrush(QPalette::Active, QPalette::ToolTipText, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Light, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Midlight, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Dark, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Mid, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette.setBrush(QPalette::Inactive, QPalette::BrightText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::Shadow, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::AlternateBase, brush1);
        palette.setBrush(QPalette::Inactive, QPalette::ToolTipBase, brush2);
        palette.setBrush(QPalette::Inactive, QPalette::ToolTipText, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Light, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Midlight, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Dark, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Mid, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Text, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::BrightText, brush);
        palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::Shadow, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::AlternateBase, brush1);
        palette.setBrush(QPalette::Disabled, QPalette::ToolTipBase, brush2);
        palette.setBrush(QPalette::Disabled, QPalette::ToolTipText, brush1);
        graphView_2->setPalette(palette);

        verticalLayout_3->addWidget(graphView_2);


        horizontalLayout_5->addLayout(verticalLayout_3);

        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setObjectName(QStringLiteral("verticalLayout_4"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        selectedColour = new QLabel(centralWidget);
        selectedColour->setObjectName(QStringLiteral("selectedColour"));

        horizontalLayout->addWidget(selectedColour);

        selectedColourViaLut = new QLabel(centralWidget);
        selectedColourViaLut->setObjectName(QStringLiteral("selectedColourViaLut"));

        horizontalLayout->addWidget(selectedColourViaLut);

        drawDataDisplay = new QLabel(centralWidget);
        drawDataDisplay->setObjectName(QStringLiteral("drawDataDisplay"));
        drawDataDisplay->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(drawDataDisplay);

        colourPercentages = new QLabel(centralWidget);
        colourPercentages->setObjectName(QStringLiteral("colourPercentages"));
        colourPercentages->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(colourPercentages);

        noLutButton = new QPushButton(centralWidget);
        noLutButton->setObjectName(QStringLiteral("noLutButton"));

        horizontalLayout->addWidget(noLutButton);

        prevPictureButton = new QPushButton(centralWidget);
        prevPictureButton->setObjectName(QStringLiteral("prevPictureButton"));

        horizontalLayout->addWidget(prevPictureButton);

        nextPictureButton = new QPushButton(centralWidget);
        nextPictureButton->setObjectName(QStringLiteral("nextPictureButton"));

        horizontalLayout->addWidget(nextPictureButton);

        pictureCloseButton = new QPushButton(centralWidget);
        pictureCloseButton->setObjectName(QStringLiteral("pictureCloseButton"));

        horizontalLayout->addWidget(pictureCloseButton);


        verticalLayout_4->addLayout(horizontalLayout);

        imageView_2 = new PictureView(centralWidget);
        imageView_2->setObjectName(QStringLiteral("imageView_2"));
        QPalette palette1;
        palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
        palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Light, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Midlight, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Dark, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Mid, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Text, brush);
        palette1.setBrush(QPalette::Active, QPalette::BrightText, brush);
        palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette1.setBrush(QPalette::Active, QPalette::Shadow, brush1);
        palette1.setBrush(QPalette::Active, QPalette::AlternateBase, brush1);
        palette1.setBrush(QPalette::Active, QPalette::ToolTipBase, brush2);
        palette1.setBrush(QPalette::Active, QPalette::ToolTipText, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Light, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Midlight, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Dark, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Mid, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::BrightText, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::Shadow, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::AlternateBase, brush1);
        palette1.setBrush(QPalette::Inactive, QPalette::ToolTipBase, brush2);
        palette1.setBrush(QPalette::Inactive, QPalette::ToolTipText, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Light, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Midlight, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Dark, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Mid, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Text, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::BrightText, brush);
        palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Shadow, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::AlternateBase, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::ToolTipBase, brush2);
        palette1.setBrush(QPalette::Disabled, QPalette::ToolTipText, brush1);
        imageView_2->setPalette(palette1);

        verticalLayout_4->addWidget(imageView_2);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setSpacing(6);
        horizontalLayout_8->setObjectName(QStringLiteral("horizontalLayout_8"));
        SatRadioButton = new QRadioButton(centralWidget);
        SatRadioButton->setObjectName(QStringLiteral("SatRadioButton"));

        horizontalLayout_8->addWidget(SatRadioButton);

        pushMiddleRadioButton = new QRadioButton(centralWidget);
        pushMiddleRadioButton->setObjectName(QStringLiteral("pushMiddleRadioButton"));

        horizontalLayout_8->addWidget(pushMiddleRadioButton);

        colourRadioButton = new QRadioButton(centralWidget);
        colourRadioButton->setObjectName(QStringLiteral("colourRadioButton"));

        horizontalLayout_8->addWidget(colourRadioButton);

        brightnessRadioButton = new QRadioButton(centralWidget);
        brightnessRadioButton->setObjectName(QStringLiteral("brightnessRadioButton"));

        horizontalLayout_8->addWidget(brightnessRadioButton);

        ShoveRadioButton = new QRadioButton(centralWidget);
        ShoveRadioButton->setObjectName(QStringLiteral("ShoveRadioButton"));

        horizontalLayout_8->addWidget(ShoveRadioButton);

        inkButton = new QPushButton(centralWidget);
        inkButton->setObjectName(QStringLiteral("inkButton"));

        horizontalLayout_8->addWidget(inkButton);

        redWarningLabel = new QLabel(centralWidget);
        redWarningLabel->setObjectName(QStringLiteral("redWarningLabel"));

        horizontalLayout_8->addWidget(redWarningLabel);

        greenWarningLabel = new QLabel(centralWidget);
        greenWarningLabel->setObjectName(QStringLiteral("greenWarningLabel"));

        horizontalLayout_8->addWidget(greenWarningLabel);

        blueWarningLabel = new QLabel(centralWidget);
        blueWarningLabel->setObjectName(QStringLiteral("blueWarningLabel"));

        horizontalLayout_8->addWidget(blueWarningLabel);

        horizontalLayout_8->setStretch(0, 3);
        horizontalLayout_8->setStretch(4, 2);

        verticalLayout_4->addLayout(horizontalLayout_8);

        waveformView_2 = new QGraphicsView(centralWidget);
        waveformView_2->setObjectName(QStringLiteral("waveformView_2"));
        QPalette palette2;
        palette2.setBrush(QPalette::Active, QPalette::WindowText, brush);
        palette2.setBrush(QPalette::Active, QPalette::Button, brush1);
        palette2.setBrush(QPalette::Active, QPalette::Light, brush1);
        palette2.setBrush(QPalette::Active, QPalette::Midlight, brush1);
        palette2.setBrush(QPalette::Active, QPalette::Dark, brush1);
        palette2.setBrush(QPalette::Active, QPalette::Mid, brush1);
        palette2.setBrush(QPalette::Active, QPalette::Text, brush);
        palette2.setBrush(QPalette::Active, QPalette::BrightText, brush);
        palette2.setBrush(QPalette::Active, QPalette::ButtonText, brush);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Active, QPalette::Window, brush1);
        palette2.setBrush(QPalette::Active, QPalette::Shadow, brush1);
        palette2.setBrush(QPalette::Active, QPalette::AlternateBase, brush1);
        palette2.setBrush(QPalette::Active, QPalette::ToolTipBase, brush2);
        palette2.setBrush(QPalette::Active, QPalette::ToolTipText, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::Button, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::Light, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::Midlight, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::Dark, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::Mid, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::Text, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::BrightText, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::Window, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::Shadow, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::AlternateBase, brush1);
        palette2.setBrush(QPalette::Inactive, QPalette::ToolTipBase, brush2);
        palette2.setBrush(QPalette::Inactive, QPalette::ToolTipText, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::WindowText, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Button, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Light, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Midlight, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Dark, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Mid, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Text, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::BrightText, brush);
        palette2.setBrush(QPalette::Disabled, QPalette::ButtonText, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Window, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Shadow, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::AlternateBase, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::ToolTipBase, brush2);
        palette2.setBrush(QPalette::Disabled, QPalette::ToolTipText, brush1);
        waveformView_2->setPalette(palette2);

        verticalLayout_4->addWidget(waveformView_2);

        verticalLayout_4->setStretch(1, 100);
        verticalLayout_4->setStretch(3, 10);

        horizontalLayout_5->addLayout(verticalLayout_4);

        horizontalLayout_5->setStretch(0, 1);
        horizontalLayout_5->setStretch(1, 3);
        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QStringLiteral("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 902, 22));
        menuLut_Designer = new QMenu(menuBar);
        menuLut_Designer->setObjectName(QStringLiteral("menuLut_Designer"));
        menuLut = new QMenu(menuBar);
        menuLut->setObjectName(QStringLiteral("menuLut"));
        menuEdit = new QMenu(menuBar);
        menuEdit->setObjectName(QStringLiteral("menuEdit"));
        MainWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName(QStringLiteral("mainToolBar"));
        MainWindow->addToolBar(Qt::BottomToolBarArea, mainToolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QStringLiteral("statusBar"));
        MainWindow->setStatusBar(statusBar);

        menuBar->addAction(menuLut_Designer->menuAction());
        menuBar->addAction(menuEdit->menuAction());
        menuBar->addAction(menuLut->menuAction());
        menuLut_Designer->addAction(actionLoad_Image);
        menuLut_Designer->addSeparator();
        menuLut_Designer->addAction(actionNew_Lut);
        menuLut_Designer->addAction(actionLoad_LUT);
        menuLut_Designer->addAction(actionSave_LUT);
        menuLut_Designer->addSeparator();
        menuLut_Designer->addAction(actionSave_As);
        menuLut_Designer->addAction(actionInclude_preLut);
        menuLut_Designer->addAction(actionExport_CUBE);
        menuLut_Designer->addAction(actionExport_ACV);
        menuLut_Designer->addSeparator();
        menuLut_Designer->addAction(actionExit);
        menuLut->addAction(actionLoad_Pre_Lut);
        menuLut->addAction(actionDisplay_Pre_Lut);
        menuLut->addAction(actionLoad_Post_Lut);
        menuLut->addAction(actionDisplay_Post_Lut);
        menuLut->addSeparator();
        menuLut->addAction(actionCDL_Window);
        menuEdit->addAction(actionSwap_Carriage);
        menuEdit->addAction(actionSwap_Lut);
        menuEdit->addSeparator();
        menuEdit->addAction(actionCheckered_Selection);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "Lut Train", 0));
        actionExit->setText(QApplication::translate("MainWindow", "E&xit", 0));
        actionLoad_Image->setText(QApplication::translate("MainWindow", "Load &Image", 0));
        actionLoad_LUT->setText(QApplication::translate("MainWindow", "&Load LUT", 0));
        actionSave_LUT->setText(QApplication::translate("MainWindow", "&Save LUT", 0));
        actionExport_CUBE->setText(QApplication::translate("MainWindow", "&Export CUBE", 0));
        actionLoad_Pre_Lut->setText(QApplication::translate("MainWindow", "Load Pre Lut", 0));
        actionDisplay_Pre_Lut->setText(QApplication::translate("MainWindow", "Display Pre Lut", 0));
        actionLoad_Post_Lut->setText(QApplication::translate("MainWindow", "Load Post Lut", 0));
        actionDisplay_Post_Lut->setText(QApplication::translate("MainWindow", "Display Post Lut", 0));
        actionInclude_preLut->setText(QApplication::translate("MainWindow", "Include preLut", 0));
        actionCDL_Window->setText(QApplication::translate("MainWindow", "CDL Window", 0));
        actionSwap_Carriage->setText(QApplication::translate("MainWindow", "Swap Carriage", 0));
        actionSwap_Lut->setText(QApplication::translate("MainWindow", "Swap Lut", 0));
        actionNew_Lut->setText(QApplication::translate("MainWindow", "&New Lut", 0));
        actionCheckered_Selection->setText(QApplication::translate("MainWindow", "Checkered Selection", 0));
        actionSave_As->setText(QApplication::translate("MainWindow", "Save LUT As...", 0));
        actionExport_ACV->setText(QApplication::translate("MainWindow", "Export ACV", 0));
        addCarriageButton->setText(QApplication::translate("MainWindow", "+", 0));
        subCarriageButton->setText(QApplication::translate("MainWindow", "-", 0));
        label_3->setText(QApplication::translate("MainWindow", "Carriage", 0));
        addLutButton->setText(QApplication::translate("MainWindow", "+", 0));
        subLutButton->setText(QApplication::translate("MainWindow", "-", 0));
        label->setText(QApplication::translate("MainWindow", "Lut", 0));
        lockLutCheckBox->setText(QApplication::translate("MainWindow", "Lock", 0));
        enabledLutCeckBox->setText(QApplication::translate("MainWindow", "Enabled", 0));
        downToolButton->setText(QApplication::translate("MainWindow", "-", 0));
        upToolButton->setText(QApplication::translate("MainWindow", "+", 0));
        equalValueButton->setText(QApplication::translate("MainWindow", "=V", 0));
        equalSatButton->setText(QApplication::translate("MainWindow", "=S", 0));
        allButton->setText(QApplication::translate("MainWindow", "All", 0));
        resetButton->setText(QApplication::translate("MainWindow", "Reset", 0));
        selectedColour->setText(QString());
        selectedColourViaLut->setText(QString());
        drawDataDisplay->setText(QApplication::translate("MainWindow", "-", 0));
        colourPercentages->setText(QApplication::translate("MainWindow", "%", 0));
        noLutButton->setText(QApplication::translate("MainWindow", "Original", 0));
        prevPictureButton->setText(QApplication::translate("MainWindow", "<", 0));
        nextPictureButton->setText(QApplication::translate("MainWindow", ">", 0));
        pictureCloseButton->setText(QApplication::translate("MainWindow", "Close", 0));
        SatRadioButton->setText(QApplication::translate("MainWindow", "Saturation", 0));
        pushMiddleRadioButton->setText(QApplication::translate("MainWindow", "Push Middle", 0));
        colourRadioButton->setText(QApplication::translate("MainWindow", "Colour", 0));
        brightnessRadioButton->setText(QApplication::translate("MainWindow", "Brightness", 0));
        ShoveRadioButton->setText(QApplication::translate("MainWindow", "Shove", 0));
        inkButton->setText(QApplication::translate("MainWindow", "Ink", 0));
        redWarningLabel->setText(QApplication::translate("MainWindow", "R", 0));
        greenWarningLabel->setText(QApplication::translate("MainWindow", "G", 0));
        blueWarningLabel->setText(QApplication::translate("MainWindow", "B", 0));
        menuLut_Designer->setTitle(QApplication::translate("MainWindow", "&File", 0));
        menuLut->setTitle(QApplication::translate("MainWindow", "Lut", 0));
        menuEdit->setTitle(QApplication::translate("MainWindow", "Edit", 0));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
