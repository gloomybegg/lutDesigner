#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include "lutTrain.h"
#include "traincoordinate.h"
#include <QDebug>
#include <QColorDialog>
#include <QInputDialog>

bool MainWindow::shiftPressed = false;
bool MainWindow::controlPressed = false;
bool MainWindow::spacePressed = false;
QString MainWindow::openLutTrain = "";
bool MainWindow::lutTrainChanged = false;

LutTrain MainWindow::lutTrain;
SelectionList MainWindow::selectionList;
PersistentStorage MainWindow::storage;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    firstPaint = true;
    ui->setupUi(this);

    /////////////////////////////////////////////////////////////////////
    // the lut squares
    ui->lutView_2->setScene(&lutRepScene);

    lutRepScene.setLabelToColour(ui->selectedColour);
    ui->imageView_2->setUIsToShowLutColour(ui->selectedColourViaLut, ui->colourPercentages);

    ui->lutView_2->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->lutView_2->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    ui->carriageSpinBox_2->setMinimum(0);
    lutRepScene.carriagePosition = 0;

    ui->lutSpinBox->setMinimum(0);
    lutRepScene.lutPosition = 0;

    lutRepScene.depth = 0;
    ui->lutDepthSlider_2->setMinimum(0);

    lutRepScene.pDepthSlider = ui->lutDepthSlider_2;
    lutRepScene.pLutPositionSpinBox = ui->lutSpinBox;
    lutRepScene.pCarriagePositionSpinBox = ui->carriageSpinBox_2;


    lutRepScene.checkLutAndDepthValidValues();
    paintOnLutControlChanges = false;
    ui->carriageSpinBox_2->setValue(lutRepScene.carriagePosition);
    ui->lutSpinBox->setValue(lutRepScene.lutPosition);
    ui->lutDepthSlider_2->setValue(lutRepScene.depth);
    paintOnLutControlChanges = true;

    /////////////////////////////////////////////////////////////////////
    ///  connect lut depth nav
    //
    connect(ui->downToolButton, SIGNAL(released()), this, SLOT(handlePrevLutLayer()));
    connect(ui->upToolButton, SIGNAL(released()), this, SLOT(handleNextLutLayer()));
    connect(ui->lutDepthSlider_2, SIGNAL(valueChanged(int)), this, SLOT(handleLutDepthSliderMoved(int)));

    // menu
    connect(ui->actionExit, SIGNAL(triggered()), this, SLOT(handleExit()));
    connect(ui->actionLoad_Image, SIGNAL(triggered()), this, SLOT(handleLoadImage()));
    connect(ui->actionExport_CUBE, SIGNAL(triggered()), this, SLOT(handleSaveCube()));
    connect(ui->actionExport_ACV, SIGNAL(triggered()), this, SLOT(handleSaveACV()));
    connect(ui->actionNew_Lut, SIGNAL(triggered()), this, SLOT(handleNewLutTrain()));
    connect(ui->actionLoad_LUT, SIGNAL(triggered()), this, SLOT(handleLoadLutTrain()));
    connect(ui->actionSave_LUT, SIGNAL(triggered()), this, SLOT(handleSaveLutTrain()));
    connect(ui->actionSave_As, SIGNAL(triggered()), this, SLOT(handleSaveAsLutTrain()));

    // menu : called after a lut load
    connect(this, SIGNAL(lutChangedFromPosition(QVector<int>)), ui->imageView_2->worker, SLOT(handleLutTrainLutChanged(QVector<int>)));
    connect(ui->actionSwap_Carriage, SIGNAL(triggered()), this, SLOT(handleSwapCarriage()));
    connect(ui->actionSwap_Lut, SIGNAL(triggered()), this, SLOT(handleSwapLut()));
    connect(ui->actionCheckered_Selection, SIGNAL(triggered()), this, SLOT(handleCheckeredSelection()));
    connect(this, SIGNAL(executeCheckeredSelection(int)), &lutRepScene, SLOT(handleCheckeredSelection(int)));

    // spin box
    connect(ui->carriageSpinBox_2, SIGNAL(valueChanged(int)), this, SLOT(carriageSpinBoxChanged(int)));
    connect(ui->lutSpinBox, SIGNAL(valueChanged(int)), this, SLOT(lutSpinBoxChanged(int)));

    // lut representation
    qRegisterMetaType<TrainCoordinate>("TrainCoordinate"); // let us pass TrainCoordinates in signals
    qRegisterMetaType<QVector<int> >("QVector<int>"); // let us pass QVector<int> in signals
    // controls in lutRepScene that change the lut and it needs updating
    connect(&lutRepScene, SIGNAL(colourPressedSignal(TrainCoordinate)), ui->imageView_2->worker, SLOT(handleColourPressed(TrainCoordinate)));
    connect(&lutRepScene, SIGNAL(emitChangedSelections()), ui->imageView_2->worker, SLOT(handleChangedSelections()));
    connect(&lutRepScene, SIGNAL(newSelectionSignal()), ui->imageView_2->worker, SLOT(handleChangedSelections()));
    connect(&lutRepScene, SIGNAL(stopApplyLutsSignal()), ui->imageView_2, SLOT(stopApplyingLuts()));    
    connect(&lutRepScene, SIGNAL(showCurrentProcessedSignal()), ui->imageView_2->worker, SLOT(applyLutTrain()));
    connect(&lutRepScene, SIGNAL(lutChangedViaSelectionSignal()), ui->imageView_2->worker, SLOT(handleLutTrainChangedViaSelection()));
    connect(&lutRepScene, SIGNAL(lutChangedSignal(QVector<int>)), ui->imageView_2->worker, SLOT(handleLutTrainLutChanged(QVector<int>)));
    connect(&lutRepScene, SIGNAL(updateLutPreviewLabel(TrainCoordinate&)), ui->imageView_2, SLOT(updateLutPreviewLabel(TrainCoordinate&)));

    // after updating the lut representation will need repainting...
    connect(ui->imageView_2->worker, SIGNAL(selectionsChangedSignal()), &lutRepScene, SLOT(handleSelectionChanged()));
    connect(ui->imageView_2->worker, SIGNAL(lutTrainChangedSignal()), &lutRepScene, SLOT(handleLutTrainChanged()));


    // gui on main screen
    connect(ui->SatRadioButton, SIGNAL(clicked(bool)), this, SLOT(handleSaturationPressed(bool)));
    connect(ui->ShoveRadioButton, SIGNAL(clicked(bool)), this, SLOT(handleShovePressed(bool)));
    connect(ui->brightnessRadioButton, SIGNAL(clicked(bool)), this, SLOT(handleBrightnessPressed(bool)));
    connect(ui->colourRadioButton, SIGNAL(clicked(bool)), this, SLOT(handleColourPressed(bool)));
    connect(ui->pushMiddleRadioButton, SIGNAL(clicked(bool)), this, SLOT(handlePushMiddlePressed(bool)));

    connect(ui->inkButton, SIGNAL(released()), this, SLOT(handleInkPressed()));

    // gui : the little text display saying a number of how much the cursor moved etc
    connect(ui->imageView_2, SIGNAL(updateDrawDataDisplaySignal(QString)), ui->drawDataDisplay, SLOT(setText(QString)));

    connect(ui->imageView_2, SIGNAL(redWarningSignal(bool)), this, SLOT(handleRedWarning(bool)));
    connect(ui->imageView_2, SIGNAL(greenWarningSignal(bool)), this, SLOT(handleGreenWarning(bool)));
    connect(ui->imageView_2, SIGNAL(blueWarningSignal(bool)), this, SLOT(handleBlueWarning(bool)));

    connect(ui->noLutButton, SIGNAL(pressed()), ui->imageView_2, SLOT(handleOrgButtonPressed()));
    connect(ui->noLutButton, SIGNAL(released()), ui->imageView_2, SLOT(handleOrgButtonReleased()));

    connect(ui->resetButton, SIGNAL(released()), &lutRepScene, SLOT(handleResetButton()));
    connect(ui->equalValueButton, SIGNAL(released()), &lutRepScene, SLOT(handleEqualValueRelease()));
    connect(ui->equalSatButton, SIGNAL(released()), &lutRepScene, SLOT(handleEqualSatRelease()));
    connect(ui->allButton, SIGNAL(released()), &lutRepScene, SLOT(handleAllRelease()));

    connect(ui->actionInclude_preLut, SIGNAL(triggered(bool)), this, SLOT(handleIncludePreLutInExport(bool)));

    connect(ui->addLutButton, SIGNAL(released()), &lutRepScene, SLOT(handleAddLutButton()));
    connect(ui->subLutButton, SIGNAL(released()), &lutRepScene, SLOT(handleRmLutButton()));

    connect(ui->addCarriageButton, SIGNAL(released()), &lutRepScene, SLOT(handleAddCarriageButton()));
    connect(ui->subCarriageButton, SIGNAL(released()), &lutRepScene, SLOT(handleRmCarriageButton()));


    // graph display
    ui->graphView_2->setScene(&graphs);
    ui->graphView_2->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphView_2->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connect(this, SIGNAL(newGraphSizeSignal(int,int)), ui->imageView_2->worker, SLOT(handleNewGraphSize(int,int)));
    connect(ui->imageView_2->worker, SIGNAL(graphPictureReadySignal(QImage*)), &graphs, SLOT(handleRequestToDraw(QImage*)));

    // waveform display
    ui->waveformView_2->setScene(&waveform);
    ui->waveformView_2->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->waveformView_2->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    connect(this, SIGNAL(newWaveformSizeSignal(int,int)), ui->imageView_2->worker, SLOT(handleNewWaveformSize(int,int)));
    connect(ui->imageView_2->worker, SIGNAL(waveformPictureReadySignal(QImage*)), &waveform, SLOT(handleRequestToDraw(QImage*)));

    // spin box key control
    connect(this, SIGNAL(setCarriagePositionSpinBox(int)), ui->carriageSpinBox_2, SLOT(setValue(int)));
    connect(this, SIGNAL(setLutPositionSpinBox(int)), ui->lutSpinBox, SLOT(setValue(int)));

    // pre and post luts
    connect(ui->actionDisplay_Pre_Lut, SIGNAL(toggled(bool)), this, SLOT(handleShowPreLut(bool)));
    connect(ui->actionDisplay_Post_Lut, SIGNAL(toggled(bool)), this, SLOT(handleShowPostLut(bool)));
    connect(ui->actionLoad_Pre_Lut, SIGNAL(triggered()), this, SLOT(handleLoadPreLut()));
    connect(ui->actionLoad_Post_Lut, SIGNAL(triggered()), this, SLOT(handleLoadPostLut()));
    connect(this, SIGNAL(applyLutTrainSignal()), ui->imageView_2->worker, SLOT(applyLutTrain()));

    // for keyboard input
    installEventFilter(this);

    // picture navition and closing
    connect(ui->prevPictureButton, SIGNAL(released()), ui->imageView_2->worker, SLOT(handlePrevImage()));
    connect(ui->nextPictureButton, SIGNAL(released()), ui->imageView_2->worker, SLOT(handleNextImage()));
    connect(ui->pictureCloseButton, SIGNAL(released()), ui->imageView_2->worker, SLOT(handleCloseImage()));
    connect(this, SIGNAL(prevPictureSignal()), ui->imageView_2->worker, SLOT(handlePrevImage()));
    connect(this, SIGNAL(nextPictureSignal()), ui->imageView_2->worker, SLOT(handleNextImage()));

    // colour on preview pressed
    connect(ui->imageView_2, SIGNAL(colourOnPicturePressedSignal(int,int,int)), &lutRepScene, SLOT(handleColourOnPreviewPressed(int,int,int)));
    connect(ui->imageView_2, SIGNAL(colourOnPicturePressedToColourInkSignal(double,double,double)), this, SLOT(setInkColour(double,double,double)));

    // let lutRepScene handle the locked and enabled check boxes
    lutRepScene.pEnabledCheckbox = ui->enabledLutCeckBox;
    lutRepScene.pLockedCheckbox = ui->lockLutCheckBox;

    connect(ui->enabledLutCeckBox, SIGNAL(clicked(bool)), &lutRepScene, SLOT(handleLutEnabled(bool)));
    connect(ui->lockLutCheckBox, SIGNAL(clicked(bool)), &lutRepScene, SLOT(handleLutLock(bool)));
    connect(&lutRepScene, SIGNAL(setDescriptionTextSignal(QString)), ui->lutDescription, SLOT(setText(QString)));
    connect(ui->lutDescription, SIGNAL(textChanged(QString)), &lutRepScene, SLOT(handleDescriptionChanged(QString)));
    connect(&lutRepScene, SIGNAL(setDescriptionEnabledSignal(bool)), ui->lutDescription, SLOT(setEnabled(bool)));

    ///////////////////////////
    shiftPressed = false;
    controlPressed = false;

    savedCubeFileSize = 33;
    includePreLutInExport = false;

    ///////////////////////////

    pCDLdialog = NULL;
    connect(ui->actionCDL_Window, SIGNAL(triggered()), this, SLOT(handleCDLdialog()));

    ///////////////////////////
    storage.load();
}

MainWindow::~MainWindow()
{
    storage.save();

    if (pCDLdialog) {
        pCDLdialog->hide();
        delete pCDLdialog;
    }

    delete ui;
}

void MainWindow::handleDontPaintOnLutControlChanges() {
    paintOnLutControlChanges = false;
}

void MainWindow::handleDoPaintOnLutControlChanges() {
    paintOnLutControlChanges = true;
}

void MainWindow::paintLutRepresentation() {
    lutRepScene.checkLutAndDepthValidValues();
    lutRepScene.draw();

    if (pCDLdialog != NULL) {
        TrainLut tl(lutRepScene.carriagePosition, lutRepScene.lutPosition);

        QString description = lutTrain.getDescription(tl);
        if (description.startsWith("*ASC_SOP"))
            pCDLdialog->setValues(description);
    }
}


void MainWindow::lutSpinBoxChanged(int newValue) {
    Q_ASSERT(newValue < lutTrain.carriageSize(lutRepScene.carriagePosition));

    lutRepScene.lutPosition = newValue;

    if (paintOnLutControlChanges)
        paintLutRepresentation();
}

void MainWindow::carriageSpinBoxChanged(int newValue) {
   Q_ASSERT(newValue < lutTrain.carriagesCount());

    lutRepScene.carriagePosition = newValue;

    if (paintOnLutControlChanges)
        paintLutRepresentation();
}

void MainWindow::handlePrevLutLayer() {
    if (lutRepScene.depth == 0)
        return;

    lutRepScene.depth--;
    ui->lutDepthSlider_2->setValue(lutRepScene.depth);
}


void MainWindow::handleNextLutLayer() {
    if (lutRepScene.depth >= (lutTrain.lutSize(lutRepScene.carriagePosition, lutRepScene.lutPosition)-1))
        return;

    lutRepScene.depth++;
    ui->lutDepthSlider_2->setValue(lutRepScene.depth);
}


void MainWindow::handleLutDepthSliderMoved(int newValue) {
    lutRepScene.depth = newValue;
    if (paintOnLutControlChanges)
        paintLutRepresentation();
}


void MainWindow::handleLoadImage() {
    QString filename = QFileDialog::getOpenFileName(this, tr("Open Image"), storage.getLoadImageFolderFromFullPath(), tr("Image Files (*.png *.jpg)"));

    if (filename.isNull())
        return;

    ui->imageView_2->load(filename);
    storage.setLoadImageFolderFromFullPath(filename);

//	emit applyLutTrainSignal();
}

void MainWindow::closeEvent(QCloseEvent *closeEvent) {
    if (lutTrainChanged) {
        QMessageBox::StandardButton reply;
        QMessageBox msgBox;
        QString qTitle = "LutTrain is not saved.";
        QString qMsg = "Exit WITHOUT saving?";
        reply = msgBox.question(this, qTitle, qMsg, QMessageBox::Yes|QMessageBox::No);
        if (reply == QMessageBox::No) {
            closeEvent->ignore();
            return;
        }
    }

    closeEvent->accept();
}


void MainWindow::handleExit() {
    if (lutTrainChanged) {
        QMessageBox::StandardButton reply;
        QMessageBox msgBox;
        QString qTitle = "LutTrain is not saved";
        QString qMsg = "Exit WITHOUT saving?";
        reply = msgBox.question(this, qTitle, qMsg, QMessageBox::Yes|QMessageBox::No);
        if (reply == QMessageBox::No)
            return;
    }

    QCoreApplication::exit();
}

void MainWindow::handleSaveACV() {
    QMessageBox::StandardButton reply;
    QMessageBox msgBox;
    QString qTitle = "ACV are not a whole LUT";
    QString qMsg = "ACV files only record the middle line of the LUT from black to white. Recording the brightness and colouring of the LUT elements in that line. Therefore much of the LUT isn't saved. Do you wish to continue?";
    reply = msgBox.question(this, qTitle, qMsg, QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::No)
        return;

    string filename = QFileDialog::getSaveFileName(this, tr("Export ACV"), storage.getExportCubeFolderFromFullPath(), tr("Acv Files (*.acv)")).toStdString();
    if (filename == "")
        return;

    lutTrain.getCompositeLut().saveAcvFile(filename);
}

void MainWindow::handleSaveCube() {
    QString filename = QFileDialog::getSaveFileName(this, tr("Export Cube"), storage.getExportCubeFolderFromFullPath(), tr("Cube Files (*.cube)"));
    if (filename == "")
        return;

    Lut ootLut(savedCubeFileSize, 1.0);
    Lut compLut = lutTrain.getCompositeLut();
    TableElement te;

    if (includePreLutInExport) {
        Pixel colour;
        const double limiter = 1.0 / (savedCubeFileSize-1);

        for (int ix_r=0; ix_r<savedCubeFileSize; ix_r++)
            for (int ix_g=0; ix_g<savedCubeFileSize; ix_g++)
                for (int ix_b=0; ix_b<savedCubeFileSize; ix_b++) {
                    colour.r = (double) ix_r * limiter;
                    colour.g = (double) ix_g * limiter;
                    colour.b = (double) ix_b * limiter;

                    ui->imageView_2->worker->preLut.apply(colour);
                    compLut.apply(colour);

                    te.set(colour);
                    ootLut.set(ix_r, ix_g, ix_b, te);
                }
    } else
        compLut.loadInto(ootLut);


    ootLut.saveCubeFile(filename.toStdString(), filename.toStdString());
    storage.setExportCubeFolderFromFullPath(filename);
}

void MainWindow::resizeEvent(QResizeEvent *) {
    lutRepScene.setSceneRect(0, 0, ui->lutView_2->width(), ui->lutView_2->height());
    graphs.setSceneRect(0, 0, ui->graphView_2->width(), ui->graphView_2->height());
    waveform.setSceneRect(0, 0, ui->waveformView_2->width(), ui->waveformView_2->height());

    emit newGraphSizeSignal(ui->graphView_2->width(), ui->graphView_2->height());
    emit newWaveformSizeSignal(ui->waveformView_2->width(), ui->waveformView_2->height());

    paintLutRepresentation();
    // TODO repaint graphs and waveform
}

void MainWindow::paintEvent(QPaintEvent *event) {
    // pass the paint command up the to the superclass
    QMainWindow::paintEvent(event);

    if (firstPaint) {
        firstPaint = false;

        lutRepScene.setSceneRect(0, 0, ui->lutView_2->width(), ui->lutView_2->height());
        graphs.setSceneRect(0, 0, ui->graphView_2->width(), ui->graphView_2->height());
        waveform.setSceneRect(0, 0, ui->waveformView_2->width(), ui->waveformView_2->height());

        emit newGraphSizeSignal(ui->graphView_2->width(), ui->graphView_2->height());
        emit newWaveformSizeSignal(ui->waveformView_2->width(), ui->waveformView_2->height());

        paintLutRepresentation();
    }
}

void MainWindow::handleInkPressed() {
    QColorDialog colourDialog;

    colourDialog.setOption(QColorDialog::ShowAlphaChannel, false);

    QColor col;
    if (colourDialog.customCount() >= 5) {
        col.setRgbF(0, 0, 0);
        colourDialog.setCustomColor(0, col);
        col.setRgbF(1, 1, 1);
        colourDialog.setCustomColor(1, col);
        col.setRgbF(1, 0, 0);
        colourDialog.setCustomColor(2, col);
        col.setRgbF(0, 1, 0);
        colourDialog.setCustomColor(3, col);
        col.setRgbF(0, 0, 1);
        colourDialog.setCustomColor(4, col);
    }

    if (colourDialog.customCount() >= 8) {
        col.setRgbF(0, 1, 1);
        colourDialog.setCustomColor(5, col);
        col.setRgbF(1, 0, 1);
        colourDialog.setCustomColor(6, col);
        col.setRgbF(1, 1, 0);
        colourDialog.setCustomColor(7, col);
    }

    col.setRgbF(ui->imageView_2->redInk, ui->imageView_2->greenInk, ui->imageView_2->blueInk);
    colourDialog.setCurrentColor(col);

    colourDialog.exec();

    QColor picked = colourDialog.currentColor();
    setInkColour((double) picked.redF(), (double) picked.greenF(), (double) picked.blueF());
}

void MainWindow::setInkColour(double red, double green, double blue) {
    ui->imageView_2->redInk = red;
    ui->imageView_2->greenInk = green;
    ui->imageView_2->blueInk = blue;

    QString styleStr;
    QTextStream(&styleStr) << "background-color: rgb(" << (int) (red * 255.0) << "," << (int) (green * 255.0) << "," << (int) (blue * 255.0) << ");";

    ui->inkButton->setStyleSheet(styleStr);
}

void MainWindow::handleShovePressed(bool) {
    ui->imageView_2->drawMode = PictureView::SHOVE_MODE;
}

void MainWindow::handleBrightnessPressed(bool) {
    ui->imageView_2->drawMode = PictureView::BRIGHTNESS_MODE;
}

void MainWindow::handleColourPressed(bool) {
    ui->imageView_2->drawMode = PictureView::COLOUR_MODE;
}

void MainWindow::handleSaturationPressed(bool) {
    ui->imageView_2->drawMode = PictureView::SATURATION_MODE;
}

void MainWindow::handlePushMiddlePressed(bool) {
    ui->imageView_2->drawMode = PictureView::PUSHMIDDLE_MODE;
}

void MainWindow::handleRedWarning(bool warningOn) {
    if (warningOn)
        ui->redWarningLabel->setStyleSheet("background-color: red;");
    else
        ui->redWarningLabel->setStyleSheet("");
}

void MainWindow::handleGreenWarning(bool warningOn) {
    if (warningOn)
        ui->greenWarningLabel->setStyleSheet("background-color: red;");
    else
        ui->greenWarningLabel->setStyleSheet("");
}


void MainWindow::handleBlueWarning(bool warningOn) {
    if (warningOn)
        ui->blueWarningLabel->setStyleSheet("background-color: red;");
    else
        ui->blueWarningLabel->setStyleSheet("");
}

bool MainWindow::eventFilter(QObject *, QEvent *event) {
    if (event->type() == QEvent::KeyPress) {
        QKeyEvent* key = static_cast<QKeyEvent*>(event);

        if (key->key() == Qt::Key_Q) {
            if (lutRepScene.lutPosition > 0)
                lutRepScene.lutPosition--;

            emit setLutPositionSpinBox(lutRepScene.lutPosition);
            return true;
        }

        if (key->key() == Qt::Key_E) {
            if (lutRepScene.lutPosition < (lutTrain.carriageSize(lutRepScene.carriagePosition)-1))
                    lutRepScene.lutPosition++;

            emit setLutPositionSpinBox(lutRepScene.lutPosition);
            return true;
        }

        if (key->key() == Qt::Key_1) {
            if (lutRepScene.carriagePosition > 0)
                lutRepScene.carriagePosition--;

            emit setCarriagePositionSpinBox(lutRepScene.carriagePosition);
            return true;
        }

        if (key->key() == Qt::Key_3) {
            if (lutRepScene.carriagePosition < (lutTrain.carriagesCount()-1))
                    lutRepScene.carriagePosition++;

            emit setCarriagePositionSpinBox(lutRepScene.carriagePosition);
            return true;
        }


        if (key->key() == Qt::Key_A) {
            handlePrevLutLayer();
            return true;
        }

        if (key->key() == Qt::Key_D) {
            handleNextLutLayer();
            return true;
        }

        if (key->key() == Qt::Key_Shift)
            shiftPressed = true;

        if (key->key() == Qt::Key_Control)
            controlPressed = true;

        if (key->key() == Qt::Key_Space)
            spacePressed = true;

        if (key->key() == Qt::Key_P) {
            emit nextPictureSignal();
            return true;
        }
        if (key->key() == Qt::Key_O) {
            emit prevPictureSignal();
            return true;
        }

    }

    if (event->type() == QEvent::KeyRelease) {
        QKeyEvent* key = static_cast<QKeyEvent*>(event);

        if (key->key() == Qt::Key_Shift)
            shiftPressed = false;

        if (key->key() == Qt::Key_Control)
            controlPressed = false;

        if (key->key() == Qt::Key_Space)
            spacePressed = false;
    }

    return false; // allow further processing of this event
}

void MainWindow::handleShowPreLut(bool checked) {
    if (ui->imageView_2->worker->preLut.getSize() == 0) {
        ui->actionDisplay_Pre_Lut->setChecked(false);
        return;
    }

    ui->imageView_2->worker->showPreLut = checked;
    emit applyLutTrainSignal();
}

void MainWindow::handleLoadPreLut() {
    QString filename = QFileDialog::getOpenFileName(this, tr("Open Lut"), storage.getLoadPrePostFolderFromFullPath(), tr("Cube Files (*.cube)"));

    if (filename.isNull() || (filename == ""))
        return;

    try {
        ui->imageView_2->worker->preLut.loadCube(filename.toStdString());

        storage.setLoadPrePostFolderFromFullPath(filename);
    } catch (const char *msg) {
        QMessageBox msgBox;
        QString qMsg = "Trouble loading CUBE file: " + QString::fromUtf8(msg);
        msgBox.setText(qMsg);
        msgBox.exec();
    }
}

void MainWindow::handleShowPostLut(bool checked) {
    if (ui->imageView_2->worker->postLut.getSize() == 0) {
        ui->actionDisplay_Post_Lut->setChecked(false);
        return;
    }

    ui->imageView_2->worker->showPostLut = checked;
    emit applyLutTrainSignal();
}

void MainWindow::handleLoadPostLut() {
    QString filename = QFileDialog::getOpenFileName(this, tr("Open Lut"), storage.getLoadPrePostFolderFromFullPath(), tr("Cube Files (*.cube)"));
    if (filename.isNull() || (filename == ""))
        return;

    try {
        ui->imageView_2->worker->postLut.loadCube(filename.toStdString());
        storage.setLoadPrePostFolderFromFullPath(filename);
    } catch (const char *msg) {
        QMessageBox msgBox;
        QString qMsg = "Trouble loading CUBE file: " + QString::fromUtf8(msg);
        msgBox.setText(qMsg);
        msgBox.exec();
    }
}

void MainWindow::handleIncludePreLutInExport(bool checked) {
    includePreLutInExport = checked;
}

void MainWindow::handleNewLutTrain() {
    MainWindow::lutTrain.initialiseTrain();

    selectionList.clear();

    lutRepScene.checkLutAndDepthValidValues();
    lutRepScene.draw();

    openLutTrain = "";
    QWidget::setWindowTitle("");

    QVector<int> allCarriages;
    for (int carriageNo=0; carriageNo<lutTrain.carriagesCount(); carriageNo++)
        allCarriages.append(carriageNo);

    emit lutChangedFromPosition(allCarriages);
    emit applyLutTrainSignal();
}

void MainWindow::handleLoadLutTrain() {
    QString filename = QFileDialog::getOpenFileName(this, tr("Open Lut Train"), storage.getLoadLUTfolderFromFullPath(), tr("Lut Train Files (*.ltr *.ltr)"));

    if (filename.isNull())
        return;

    try {
        MainWindow::lutTrain.load(filename);
    } catch (const char *msg) {
        QMessageBox msgBox;
        QString qMsg = "Trouble loading lutTrain file: " + QString::fromUtf8(msg);
        msgBox.setText(qMsg);
        msgBox.exec();
        return;
    }

    storage.setLoadLUTfolderFromFullPath(filename);
    openLutTrain = filename;
    QWidget::setWindowTitle(filename);

    selectionList.clear();

    lutRepScene.checkLutAndDepthValidValues();
    lutRepScene.draw();


    QVector<int> allCarriages;
    for (int carriageNo=0; carriageNo<lutTrain.carriagesCount(); carriageNo++)
        allCarriages.append(carriageNo);

    emit lutChangedFromPosition(allCarriages);
    emit applyLutTrainSignal();
}

void MainWindow::handleSaveLutTrain() {
    QString filename;

    if (openLutTrain == "") {
        filename = QFileDialog::getSaveFileName(this, tr("Save Lut Train"), storage.getSaveLUTfolderFromFullPath(), tr("Lut Train Files (*.ltr)"));
        if ((filename.isNull()) || (filename == ""))
            return;

        openLutTrain = filename;
        QWidget::setWindowTitle(filename);
    } else {
        filename = openLutTrain;
    }

    try {
        MainWindow::lutTrain.save(filename);
    } catch (const char *msg) {
        QMessageBox msgBox;
        QString qMsg = "Trouble loading lutTrain file: " + QString::fromUtf8(msg);
        msgBox.setText(qMsg);
        msgBox.exec();
        return;
    }

    storage.setSaveLUTfolderFromFullPath(filename);
    lutTrainChanged = false;
}

void MainWindow::handleSaveAsLutTrain() {
    openLutTrain = "";
    handleSaveLutTrain();
}

void MainWindow::handleCDLdialog() {
    if (!pCDLdialog) {
        pCDLdialog = new CdlDialog(this);
    }

    selectionList.clear();
    int white = lutTrain.lutSize(lutRepScene.carriagePosition, lutRepScene.lutPosition)-1;
    TrainCoordinate tc;
    tc.red = white;
    tc.green = white;
    tc.blue = white;
    tc.carriage = lutRepScene.carriagePosition;
    tc.position = lutRepScene.lutPosition;

    selectionList.appendSelection(tc);

    TrainLut tl(lutRepScene.carriagePosition, lutRepScene.lutPosition);

    QString description = lutTrain.getDescription(tl);
    if (description.startsWith("*ASC_SOP"))
        pCDLdialog->setValues(description);

    pCDLdialog->show();
    pCDLdialog->raise();
    pCDLdialog->activateWindow();
}

void MainWindow::handleSwapCarriage() {
    if (lutRepScene.carriagePosition > (MainWindow::lutTrain.carriagesCount()-2))
        return;

    lutTrain.swapCarriageWithNext(lutRepScene.carriagePosition);

    lutRepScene.checkLutAndDepthValidValues();
    lutRepScene.draw();

    QVector<int> posList;
    posList.append(lutRepScene.carriagePosition);
    emit lutChangedFromPosition(posList);
    emit applyLutTrainSignal();

}

void MainWindow::handleSwapLut() {
    if (lutRepScene.carriagePosition > (MainWindow::lutTrain.carriagesCount()-1))
        return;

    int lutsInCarriage = lutTrain.carriageSize(lutRepScene.carriagePosition);

    if (lutRepScene.lutPosition > (lutsInCarriage-2))
        return;

    lutTrain.swapLutWithNext(lutRepScene.carriagePosition, lutRepScene.lutPosition);

    lutRepScene.checkLutAndDepthValidValues();
    lutRepScene.draw();

    QVector<int> posList;
    posList.append(lutRepScene.carriagePosition);
    emit lutChangedFromPosition(posList);
    emit applyLutTrainSignal();
}

void MainWindow::handleCheckeredSelection() {
    bool okPressed;
    int checkWidth = QInputDialog::getInt(this, "Enter Check width",
                                 "Width:", 1, 1, 5, 1, &okPressed);
    if (!okPressed)
        return;

    emit executeCheckeredSelection(checkWidth);
}
