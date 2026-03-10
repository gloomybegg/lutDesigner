#include "pictureview.h"
#include <QResizeEvent>
#include <QDebug>
#include "mainwindow.h"
#include "QMessageBox"

PictureView::PictureView(QWidget *parent) :
    QGraphicsView(parent) {

    // associated a scene with the main image view
    setScene(&scene);

    worker = new PictureThreadWorker;
    worker->moveToThread(&workerThread);
    connect(&workerThread, SIGNAL(finished()), worker, SLOT(deleteLater()));

    connect(this, SIGNAL(setSizeSignal(const QSize*)), worker, SLOT(getSize(const QSize*)));

    connect(this, SIGNAL(loadFileSignal(QString)), worker, SLOT(load(QString)));
    connect(worker, SIGNAL(loadFinishedSignal(int)), this, SLOT(loadFileResult(int)));

    //    connect(this, SIGNAL(closeSignal(int)), worker, SLOT(close(int)));

    connect(this, SIGNAL(showSignal(int)), worker, SLOT(show(int)));
    connect(worker, SIGNAL(showResultSignal(QImage*)), this, SLOT(showResult(QImage*)));

    connect(this, SIGNAL(forceReloadSignal()), worker, SLOT(reloadImages()));

    connect(this, SIGNAL(applyLutTrainSignal()), worker, SLOT(applyLutTrain()));
    connect(this, SIGNAL(lutChangedViaSelectionSignal()), worker, SLOT(handleLutTrainChangedViaSelection()));

    connect(this, SIGNAL(noLutSignal()), worker, SLOT(noLut()));

    currentSize = size();
    emit setSizeSignal(&currentSize);

    workerThread.start();

    redInk = 1.0;
    greenInk = 1.0;
    blueInk = 1.0;

    connect(&onlyUseLatest, SIGNAL(timeout()), this, SLOT(updateLutAndApply()));
    connect(&waitForResizesToSettleDown, SIGNAL(timeout()), this, SLOT(resizeHasSettledDown()));
}

PictureView::~PictureView() {
    workerThread.quit();
    workerThread.wait();
}

void PictureView::load(const QString &filename) {
    emit loadFileSignal(filename); // to worker
}

void PictureView::loadFileResult(int result) { // from worker
    if (result == worker->ERROR) {
        QMessageBox msgBox;
        QString qMsg = "Trouble loading image file";
        msgBox.setText(qMsg);
        msgBox.exec();
        return;
    }

    show(result);
    emit applyLutTrainSignal();
}

void PictureView::show(int picNumber) {
    emit showSignal(picNumber); // to worker
}

void PictureView::showResult(QImage *image=0) { // from worker
    scene.clear();
    if (image != 0) {
        onScreenImage = *image;
        onScreenPixmap.convertFromImage(*image);
        scene.addPixmap(onScreenPixmap);
    }
}

int PictureView::pictureCount() {
    return worker->processedPictureList.size();
}

void PictureView::resizeEvent(QResizeEvent *event) {
    currentSize.setWidth(event->size().width());
    currentSize.setHeight(event->size().height());

    waitForResizesToSettleDown.start(200);
}

void PictureView::resizeHasSettledDown() {
    waitForResizesToSettleDown.stop();

    emit setSizeSignal(&currentSize);
    emit forceReloadSignal();
}

void PictureView::mousePressEvent(QMouseEvent *event) {
    QPointF pt = event->pos();

    if (MainWindow::spacePressed) {
        qDebug() << "start mouse at " << pt.x() << " " << pt.y();

        QRectF rect = sceneRect();
        //    qDebug() << "x:" << rect.x() << " y:" << rect.y() << " width:" << rect.width() << " height:" << rect.height();
        const QPointF scenePt = mapToScene(pt.x(), pt.y());
        qDebug() << "x:" << scenePt.x() << " y:" << scenePt.y();

        Q_ASSERT(scenePt.x() < rect.width());
        Q_ASSERT(scenePt.y() < rect.height());

        if (worker->currentPicture == -1)
            return;

              QRgb colour = onScreenImage.pixel(scenePt.x(), scenePt.y());
//       QRgb colour = worker->originalList[worker->currentPicture].pixel(scenePt.x(), scenePt.y());

        double r = (double) ((colour & 0xFF0000) >> 16) / 255.0;
        double g = (double) ((colour & 0x00FF00) >>  8) / 255.0;
        double b = (double) (colour & 0x0000FF) / 255.0;

        emit colourOnPicturePressedToColourInkSignal(r, g, b);
        return;
    }

    if (MainWindow::controlPressed) {
        // control is pressed with a click. Take a sample of the colour and highlight, in the current lut, the responible entries in that lut
        qDebug() << "start mouse at " << pt.x() << " " << pt.y();

        QRectF rect = sceneRect();
        //    qDebug() << "x:" << rect.x() << " y:" << rect.y() << " width:" << rect.width() << " height:" << rect.height();
        const QPointF scenePt = mapToScene(pt.x(), pt.y());
        qDebug() << "x:" << scenePt.x() << " y:" << scenePt.y();

        Q_ASSERT(scenePt.x() < rect.width());
        Q_ASSERT(scenePt.y() < rect.height());

        if (worker->currentPicture == -1)
            return;

//              QRgb colour = onScreenImage.pixel(scenePt.x(), scenePt.y());
        Pixel *pPixel = &worker->originalList[worker->currentPicture].data[(int) scenePt.x()][(int) scenePt.y()];
        int r = (int) (255.0 * pPixel->r);
        int g = (int) (255.0 * pPixel->g);
        int b = (int) (255.0 * pPixel->b);

        emit colourOnPicturePressedSignal(r, g, b);
        return;
    }

    if (drawMode == PUSHMIDDLE_MODE) {
        pushModeAverage.r = 0;
        pushModeAverage.g = 0;
        pushModeAverage.b = 0;
    }

    strokeStart = pt.y();
    int selectionCount = MainWindow::selectionList.getSize();
    for (int selectionListPos=0; selectionListPos<selectionCount;selectionListPos++) {
        TrainCoordinate selection = MainWindow::selectionList.getSelection(selectionListPos);
        selection.startValue = MainWindow::lutTrain.getTableElement(selection);
        MainWindow::selectionList.setSelection(selectionListPos, selection);

        if (drawMode == PUSHMIDDLE_MODE) {
            pushModeAverage.r += selection.startValue.r;
            pushModeAverage.g += selection.startValue.g;
            pushModeAverage.b += selection.startValue.b;
        }
    }

    if (drawMode == PUSHMIDDLE_MODE) {
        pushModeAverage.r = pushModeAverage.r / selectionCount;
        pushModeAverage.g = pushModeAverage.g / selectionCount;
        pushModeAverage.b = pushModeAverage.b / selectionCount;
    }
}

void PictureView::mouseMoveEvent(QMouseEvent *event) {
    if (MainWindow::controlPressed)
        return;

    QPointF pt = event->pos();
    //    if ((pt.x() >= width()) || (pt.x() < 0) || (pt.y() >= height()) || (pt.y() < 0))
    //        return;

    qDebug() << "mouse at " << ((pt.y() - strokeStart) / height());

    const double movement = (strokeStart - pt.y()) / height();

    if ((MainWindow::selectionList.getSize() == 0) || (worker->currentPicture == -1))
        return;

    TableElement newValue;
    bool redWarningGiven = false;
    bool greenWarningGiven = false;
    bool blueWarningGiven = false;

    for (int selectionListPos=0; selectionListPos<MainWindow::selectionList.getSize();selectionListPos++) {
        TrainCoordinate selection = MainWindow::selectionList.getSelection(selectionListPos);
        TrainLut carriageLutCoord(selection.carriage, selection.position);
        if (MainWindow::lutTrain.getLocked(carriageLutCoord))
            continue;

        newValue = selection.startValue;

        if (drawMode == SHOVE_MODE) {
            QString msg;
            emit updateDrawDataDisplaySignal(msg.sprintf("%.2lf", movement));

                newValue.r = (selection.startValue.r + movement * redInk);
                if ((newValue.r > 10.0) || (newValue.r < -10.0)) {
                    if (!redWarningGiven) {
                        emit redWarningSignal(true);
                        redWarningGiven = true;
                    }

                    if (newValue.r > 10.0)
                        newValue.r = 10.0;
                    else if (newValue.r < -10.0)
                        newValue.r = -10.0;
                }

                newValue.g = (selection.startValue.g + movement * greenInk);
                if ((newValue.g > 10.0) || (newValue.g < -10.0)) {
                    if (!greenWarningGiven) {
                        emit greenWarningSignal(true);
                        greenWarningGiven = true;
                    }

                    if (newValue.g > 10.0)
                        newValue.g = 10.0;
                    else if (newValue.g < -10.0)
                        newValue.g = -10.0;
                }

                newValue.b = (selection.startValue.b + movement * blueInk);
                if ((newValue.b > 10.0) || (newValue.b < -10.0)) {
                    if (!blueWarningGiven) {
                        emit blueWarningSignal(true);
                        blueWarningGiven = true;
                    }

                    if (newValue.b > 10.0)
                        newValue.b = 10.0;
                    else if (newValue.b < -10.0)
                        newValue.b = -10.0;
                }
        } else if ((drawMode == BRIGHTNESS_MODE) || (drawMode == COLOUR_MODE)) {
            QString msg;
            emit updateDrawDataDisplaySignal(msg.sprintf("%.2lf", movement));
            double orgBrightness = 0;

			if (drawMode == COLOUR_MODE)
                orgBrightness = (selection.startValue.r + selection.startValue.g + selection.startValue.b) / 3.0;

                newValue.r = (selection.startValue.r + movement*selection.startValue.r * redInk);
                if ((newValue.r > 10.0) || (newValue.r < -10.0)) {
                    if (!redWarningGiven) {
                        emit redWarningSignal(true);
                        redWarningGiven = true;
                    }

                    if (newValue.r > 10.0)
                        newValue.r = 10.0;
                    else if (newValue.r < -10.0)
                        newValue.r = -10.0;
                }

                newValue.g = (selection.startValue.g + movement*selection.startValue.g * greenInk);
                if ((newValue.g > 10.0) || (newValue.g < -10.0)) {
                    if (!greenWarningGiven) {
                        emit greenWarningSignal(true);
                        greenWarningGiven = true;
                    }

                    if (newValue.g > 10.0)
                        newValue.g = 10.0;
                    else if (newValue.g < -10.0)
                        newValue.g = -10.0;
                }

                newValue.b = (selection.startValue.b + movement*selection.startValue.b * blueInk);
                if ((newValue.b > 10.0) || (newValue.b < -10.0)) {
                    if (!blueWarningGiven) {
                        emit blueWarningSignal(true);
                        blueWarningGiven = true;
                    }

                    if (newValue.b > 10.0)
                        newValue.b = 10.0;
                    else if (newValue.b < -10.0)
                        newValue.b = -10.0;
                }
			if (drawMode == COLOUR_MODE) {
                double gainedBrightness = ((newValue.r + newValue.g + newValue.b) / 3.0) - orgBrightness;

                newValue.r -= gainedBrightness;
                newValue.g -= gainedBrightness;
                newValue.b -= gainedBrightness;
			}

        } else if (drawMode == SATURATION_MODE) {
            double satMovement;

            if (MainWindow::shiftPressed)
                satMovement = (5.0*movement)+1.0;
            else
                satMovement = movement+1.0;

            if (satMovement < 0)
                satMovement = 0;

            QString msg;
            emit updateDrawDataDisplaySignal(msg.sprintf("%.2lf", satMovement));

            double totalInk = (redInk + greenInk + blueInk);
            if (totalInk == 0)
                return;

            double average = (selection.startValue.r * redInk) +
                    (selection.startValue.g * greenInk) +
                    (selection.startValue.b * blueInk);

            average = average / totalInk;

            newValue.r = average + satMovement*(selection.startValue.r - average);
            if (((newValue.r > 10.0) || (newValue.r < -10.0)) && !redWarningGiven) {
                emit redWarningSignal(true);
                redWarningGiven = true;
            }

            newValue.g = average + satMovement*(selection.startValue.g - average);
            if (((newValue.g > 10.0) || (newValue.g < -10.0)) && !greenWarningGiven) {
                emit greenWarningSignal(true);
                greenWarningGiven = true;
            }

            newValue.b = average + satMovement*(selection.startValue.b - average);
            if (((newValue.b > 10.0) || (newValue.b < -10.0)) && !blueWarningGiven) {
                emit blueWarningSignal(true);
                blueWarningGiven = true;
            }

            if ((newValue.r > 10.0) || (newValue.r < -10.0) || (newValue.g > 10.0) || (newValue.g < -10.0) || (newValue.b > 10.0) || (newValue.b < -10.0))
                newValue = MainWindow::lutTrain.getTableElement(selection);
        } else if (drawMode == PUSHMIDDLE_MODE) {
            double pushMovement;

            if (MainWindow::shiftPressed)
                pushMovement = (5.0*movement)+1.0;
            else
                pushMovement = movement+1.0;

            if (pushMovement < 0)
                pushMovement = 0;

            QString msg;
            emit updateDrawDataDisplaySignal(msg.sprintf("%.2lf", pushMovement));

            newValue.r = pushModeAverage.r + pushMovement*(selection.startValue.r - pushModeAverage.r);
            newValue.g = pushModeAverage.g + pushMovement*(selection.startValue.g - pushModeAverage.g);
            newValue.b = pushModeAverage.b + pushMovement*(selection.startValue.b - pushModeAverage.b);

            if (((newValue.r > 10.0) || (newValue.r < -10.0)) && !redWarningGiven) {
                emit redWarningSignal(true);
                redWarningGiven = true;
            }

            if (((newValue.g > 10.0) || (newValue.g < -10.0)) && !greenWarningGiven) {
                emit greenWarningSignal(true);
                greenWarningGiven = true;
            }

            if (((newValue.b > 10.0) || (newValue.b < -10.0)) && !blueWarningGiven) {
                emit blueWarningSignal(true);
                blueWarningGiven = true;
            }


            if ((newValue.r > 10.0) || (newValue.r < -10.0) || (newValue.g > 10.0) || (newValue.g < -10.0) || (newValue.b > 10.0) || (newValue.b < -10.0))
                newValue = MainWindow::lutTrain.getTableElement(selection);
        }


        //        selectedLut->set(selection.red, selection.green, selection.blue, newValue);
        MainWindow::lutTrain.setTableElement(selection, newValue);
        //               qDebug() << "setting " << selection.red << ", " << selection.green << ", " << selection.blue << " to [" << newValue.r << "," << newValue.g << "," << newValue.b << "]";
        MainWindow::lutTrainChanged = true;
    }

    if (!redWarningGiven)
        emit redWarningSignal(false);
    if (!greenWarningGiven)
        emit greenWarningSignal(false);
    if (!blueWarningGiven)
        emit blueWarningSignal(false);


    stopApplyingLuts();

    onlyUseLatest.start(100);
}

void PictureView::updateLutAndApply() {
    onlyUseLatest.stop();

    if (MainWindow::selectionList.getSize() > 0) {
        TrainCoordinate tc = MainWindow::selectionList.getSelection(0);
        updateLutPreviewLabel(tc);
    }

    emit lutChangedViaSelectionSignal();
    emit applyLutTrainSignal();
}

void PictureView::mouseReleaseEvent(QMouseEvent *) {
    emit redWarningSignal(false);
    emit greenWarningSignal(false);
    emit blueWarningSignal(false);
    emit updateDrawDataDisplaySignal("-");
}

void PictureView::stopApplyingLuts() {
    if (worker->currentJob == PictureThreadWorker::APPLYING_FILTER) {
        qDebug() << "request to leave applying lut made. Thread ID:" << QThread::currentThread()->currentThreadId();
        worker->leaveWhenYouCan = true;
    }
    if (worker->currentJob == PictureThreadWorker::UPDATING_LUTS) {
        qDebug() << "request to leave updating luts made. Thread ID:" << QThread::currentThread()->currentThreadId();
        MainWindow::lutTrain.leaveWhenYouCan = true;
    }
}

void PictureView::handleOrgButtonPressed() {
    emit noLutSignal();
}
void PictureView::handleOrgButtonReleased() {
    if (worker->currentPicture == -1)
        return;

    emit showSignal(worker->currentPicture);
}

void PictureView::setUIsToShowLutColour(QLabel *label, QLabel *aPercentagesLabel) {
    pShowLutColourBlockLabel = label;
    pPercentagesLabel = aPercentagesLabel;
}

void PictureView::updateLutPreviewLabel(TrainCoordinate &tc) {
    QString values;
    TableElement newColour = MainWindow::lutTrain.getTableElement(tc);

    values.sprintf("%.1lf%% %.1lf%% %.1lf%%", 100.0 * newColour.r, 100.0 * newColour.g, 100.0 * newColour.b);
    pPercentagesLabel->setText(values);

    // limit colours when it comes to showing an actual colour patch
    if (newColour.r < 0)
        newColour.r = 0;
    if (newColour.r > 1)
        newColour.r = 1;
    if (newColour.g < 0)
        newColour.g = 0;
    if (newColour.g > 1)
        newColour.g = 1;
    if (newColour.b < 0)
        newColour.b = 0;
    if (newColour.b > 1)
        newColour.b = 1;

    pShowLutColourBlockLabel->setAutoFillBackground(true); //# This is important!!
    if ((newColour.r + newColour.g + newColour.b) < 1.5)
        values.sprintf("QLabel { color: rgb(255, 255, 255); background-color: rgb(%d, %d, %d); }", (int) (255*newColour.r), (int) (255*newColour.g), (int) (255*newColour.b));
    else
        values.sprintf("QLabel { color: rgb(0, 0, 0); background-color: rgb(%d, %d, %d); }", (int) (255*newColour.r), (int) (255*newColour.g), (int) (255*newColour.b));

    pShowLutColourBlockLabel->setStyleSheet(values);

    double expand =  (double) (MainWindow::lutTrain.lutSize(tc.carriage, tc.position)-1);
    if (LutRepScene::nearlyTheSame((double) tc.red / expand, newColour.r) &&
            LutRepScene::nearlyTheSame((double) tc.green / expand, newColour.g) &&
            LutRepScene::nearlyTheSame((double) tc.blue / expand, newColour.b)) {
        pShowLutColourBlockLabel->setText("");
    } else {
        pShowLutColourBlockLabel->setText(" o");
    }
}
