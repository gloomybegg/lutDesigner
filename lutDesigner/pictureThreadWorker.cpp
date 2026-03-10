#include "pictureThreadWorker.h"
#include <QMessageBox>
#include <QtDebug>
#include "mainwindow.h"
#include <math.h>
#include "Png.h"
#include "Jpeg.h"

PictureThreadWorker::PictureThreadWorker(QObject *parent) :
    QObject(parent)
{
    leaveWhenYouCan = false;
    currentPicture = -1;
    graphWidth = -1;
    graphHeight = -1;
    waveformWidth = -1;
    waveformHeight = -1;
    showPreLut = false;
    showPostLut = false;
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
void PictureThreadWorker::getSize(const QSize *size) {
    width = size->width();
    height = size->height();
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */

void PictureThreadWorker::turnRasterIntoQImage(QImage &image, Raster &raster) {
    if ((image.width() != raster.width) || (image.height() != raster.height)) {
        qDebug() << "PictureThreadWorker::turnRasterIntoQImage given Image and Raster of different sizes";
        throw("PictureThreadWorker::turnRasterIntoQImage given Image and Raster of different sizes");
    }

   if ((image.format() != QImage::Format_ARGB32) && (image.format() != QImage::Format_RGB32)) {
    qDebug() << "PictureThreadWorker::turnRasterIntoQImage given Image with wrong format";
	throw("PictureThreadWorker::turnRasterIntoQImage given Image with wrong format");
   }

    uint pixel;
    for (int iy=0; iy<raster.height; iy++)
        for (int ix=0; ix<raster.width; ix++) {
            pixel = (0xFF000000) |
                    (((int) ((raster.data[ix][iy].r) * 255.0)) << 16) |
                    (((int) ((raster.data[ix][iy].g) * 255.0)) << 8) |
                    ((int) ((raster.data[ix][iy].b) * 255.0));
            image.setPixel(ix, iy, pixel);
        }
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* * scaledRaster must already be allocated */
int PictureThreadWorker::loadFileAndScale(QString filename, Raster &scaledRaster) {
    Raster raster;

    if (filename.endsWith(".png", Qt::CaseInsensitive)) {
        bool really16bit = Png::load(filename.toStdString(), raster);

    } else if ((filename.endsWith(".jpg", Qt::CaseInsensitive)) || (filename.endsWith(".jpeg", Qt::CaseInsensitive))) {
        Jpeg::load(filename.toStdString(), raster);
    } else
        return ERROR;

    int aspectWidth, aspectHeight;
    double aspect = (double) raster.width / (double) raster.height;
    aspectHeight = (int) ((double) width / aspect);

    if (aspectHeight > height) {
        aspectHeight = height;

        aspectWidth = (int) ((double) height * aspect);
    } else
        aspectWidth = width;

    scaledRaster.allocateRaster(aspectWidth, aspectHeight);
    raster.shrinkInto(scaledRaster);

    return OK;
}


void PictureThreadWorker::load(const QString &filename) {
    Raster scaledRaster;
    currentJob = LOADING_IMAGES;

    if (loadFileAndScale(filename, scaledRaster) == ERROR) {
        emit loadFinishedSignal(ERROR);
        currentJob = IDLE;
        return;
    }

    QImage scaledImage(scaledRaster.width, scaledRaster.height, QImage::Format_ARGB32);

    turnRasterIntoQImage(scaledImage, scaledRaster);
    processedPictureList.append(scaledImage);
    originalList.append(scaledRaster);
    pictureFilenames.append(filename);
    emit loadFinishedSignal(processedPictureList.size()-1);
    drawWaveform();
    currentJob = IDLE;
}

void PictureThreadWorker::reloadImages() {
    Raster scaledRaster;

    currentJob = LOADING_IMAGES;

    leaveWhenYouCan = false;
    qDebug() << "in reload images. Thread ID:" << QThread::currentThread()->currentThreadId();

    for (int ix=0; ix<processedPictureList.size(); ix++) {
        if (loadFileAndScale(pictureFilenames[ix], scaledRaster) == ERROR) {
            emit loadFinishedSignal(ERROR);
            currentJob = IDLE;
            qDebug() << "leaving reload images due to error";
            return;
        }

        if (leaveWhenYouCan) {
            leaveWhenYouCan = false;
            currentJob = IDLE;
            qDebug() << "asked to leave reload images";
            return;
        }

        QImage scaledImage(scaledRaster.width, scaledRaster.height, QImage::Format_ARGB32);

        turnRasterIntoQImage(scaledImage, scaledRaster);
        processedPictureList[ix] = scaledImage;
        originalList[ix] = scaledRaster;

        scaledRaster.deleteRaster();
    }

    if (currentPicture != -1)
        applyLutTrain();

    qDebug() << "leaving reload images normally";
    currentJob = IDLE;
}

void PictureThreadWorker::close(int picNumber) {
    if (processedPictureList.size() == 1)
        return;

    processedPictureList.removeAt(picNumber);
    originalList.removeAt(picNumber);
    pictureFilenames.removeAt(picNumber);

    if (--currentPicture == -1)
        currentPicture = 0;

    emit(showResultSignal(&processedPictureList[currentPicture]));
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */

void PictureThreadWorker::show(int picNumber) {
    currentPicture = picNumber;
    emit showResultSignal(&processedPictureList[picNumber]);
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
void PictureThreadWorker::applyLutTrain() {
    applyLut(MainWindow::lutTrain);
}


void PictureThreadWorker::applyLut(LutTrain &lutTrain) {
    Lut lut = lutTrain.getCompositeLut();
    applyLut(lut);
}

void PictureThreadWorker::applyLut(Lut &lut, bool usePostLut) {
    int x, y, imageWidth, imageHeight;
    QRgb imagePixel;
    QImage *pProcessed;
    Raster *pOriginial;
    Pixel pixel;

    leaveWhenYouCan = false;
    currentJob = APPLYING_FILTER;
    qDebug() << "in applyLut. Thread ID:" << QThread::currentThread()->currentThreadId();

    int ix = currentPicture;
    for (int picCount=0; picCount<processedPictureList.size(); picCount++) {
        pOriginial =  &originalList[ix];
        pProcessed = &processedPictureList[ix];

        imageWidth = pOriginial->width;
        imageHeight = pOriginial->height;

        Q_ASSERT(pProcessed->width() == imageWidth);
        Q_ASSERT(pProcessed->height() == imageHeight);

        for (y=0; y<imageHeight; y++) {
            if (leaveWhenYouCan) {
                leaveWhenYouCan = false;
                currentJob = IDLE;
                qDebug() << "asked to leave applyLut";
                return;
            }

            for (x=0; x<imageWidth; x++) {
                pixel = pOriginial->data[x][y];

                if (showPreLut) {
                    preLut.apply(pixel);
                    if (pixel.r > 1)
                        pixel.r = 1;
                    if (pixel.r < 0)
                        pixel.r = 0;
                    if (pixel.g > 1)
                        pixel.g = 1;
                    if (pixel.g < 0)
                        pixel.g = 0;
                    if (pixel.b > 1)
                        pixel.b = 1;
                    if (pixel.b < 0)
                        pixel.b = 0;
                }

                lut.apply(pixel);
                if (pixel.r > 1)
                    pixel.r = 1;
                if (pixel.r < 0)
                    pixel.r = 0;
                if (pixel.g > 1)
                    pixel.g = 1;
                if (pixel.g < 0)
                    pixel.g = 0;
                if (pixel.b > 1)
                    pixel.b = 1;
                if (pixel.b < 0)
                    pixel.b = 0;

                if (showPostLut && usePostLut) {
                    postLut.apply(pixel);
                    if (pixel.r > 1)
                        pixel.r = 1;
                    if (pixel.r < 0)
                        pixel.r = 0;
                    if (pixel.g > 1)
                        pixel.g = 1;
                    if (pixel.g < 0)
                        pixel.g = 0;
                    if (pixel.b > 1)
                        pixel.b = 1;
                    if (pixel.b < 0)
                        pixel.b = 0;
                }

                imagePixel = 0xFF000000 +
                        (((QRgb) (pixel.r * 255.0)) << 16) +
                        (((QRgb) (pixel.g * 255.0)) <<  8) +
                        (QRgb) (pixel.b * 255.0);

                pProcessed->setPixel(x, y, imagePixel);
            }
        }

        if (ix == currentPicture) {
            emit showResultSignal(pProcessed);
            drawWaveform();
        }

        if (++ix == processedPictureList.size())
            ix = 0;
    }


    qDebug() << "leaving applyLut normally";
    currentJob = IDLE;
}

void PictureThreadWorker::noLut() {
	QImage image(originalList[currentPicture].width, originalList[currentPicture]. height, QImage::Format_ARGB32);

    if (currentPicture == -1)
	return;

        turnRasterIntoQImage(image, originalList[currentPicture]);
	noLutImage = image;
        emit showResultSignal(&noLutImage);
}


/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
void PictureThreadWorker::handleChangedSelections() {
    qDebug() << "in handleChangedSelections";
    if (currentPicture == -1)
        return;
    emit selectionsChangedSignal();
    showSelection();
    qDebug() << "leaving handleChangedSelections";
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
void PictureThreadWorker::handleColourPressed(TrainCoordinate lutTrainPos) {
    qDebug() << "in handleColourPressed. Thread ID:" << QThread::currentThread()->currentThreadId();

    if (currentPicture == -1)
        return;

    updateSelection(lutTrainPos);
    showSelection();
}

void PictureThreadWorker::updateSelection(TrainCoordinate &lutTrainPos) {
    if (currentPicture == -1)
        return;

    if (MainWindow::shiftPressed) {
        int indexInSelectionList;
        // if one is already selected at this position, remove the selection
        bool foundOne = false;
        for (int ix=0; ix<MainWindow::selectionList.getSize(); ix++)
            if ((indexInSelectionList = MainWindow::selectionList.indexOf(lutTrainPos)) != -1) {
                foundOne = true;
                MainWindow::selectionList.removeSelectionAt(indexInSelectionList);
                break;
            }

        if (!foundOne) {
            // there wasn't one at this position, so add a new selection
            MainWindow::selectionList.appendSelection(lutTrainPos);
        }
    } else {
        MainWindow::selectionList.clear();
        MainWindow::selectionList.appendSelection(lutTrainPos);
    }

    emit selectionsChangedSignal(); // update the gui in lutRepScene

//    qDebug() << "Selection size " << MainWindow::selectionList.getSize();
}

/*
 * This version of showSelections takes ages on bigger luts but is good for
 * showing the user how much a selections effects the Picture
 */
void PictureThreadWorker::showSelectionGradual() {
    Lut carriageSelections(LutTrain::maxLutSize, 1.0);

    TableElement on, olderValue, te;
    Pixel selectionBrightness;

    /* make a lut that highlights the users selection */
    on.r = 1.0;
    on.g = 1.0;
    on.b = 1.0;
    on.assigned = true;
    carriageSelections.setZero();

    double maxLutSizem1 = LutTrain::maxLutSize-1;

    Lut accumulateSum(MainWindow::lutTrain.maxLutSize, 1.0);
    accumulateSum.identity();
    Lut allSelections(MainWindow::lutTrain.compositeLutSize, 1.0);
    allSelections.setZero();

    if (MainWindow::selectionList.getSize() == 0)
        return;

	// selections can only be in one carriage. use the carriage from the first selected colour
    int selectedCarriage = MainWindow::selectionList.getSelection(0).carriage;

    // make a composite white on black lut representing the selections (in this carriage)
    for (int selectionPos=0; selectionPos<MainWindow::selectionList.getSize(); selectionPos++) {
        const TrainCoordinate &tc = MainWindow::selectionList.getSelection(selectionPos);

        if (tc.carriage != selectedCarriage)
            continue;

        // make a lut with the selection colour pure white
        Lut whiteSelection(MainWindow::lutTrain.lutSize(tc.carriage, tc.position), 1.0);
        whiteSelection.setZero();
        whiteSelection.set(tc.red, tc.green, tc.blue, on);

        for (int lut_r=0; lut_r<MainWindow::lutTrain.maxLutSize; lut_r++)
            for (int lut_g=0; lut_g<MainWindow::lutTrain.maxLutSize; lut_g++)
                for (int lut_b=0; lut_b<MainWindow::lutTrain.maxLutSize; lut_b++) {
                    selectionBrightness.r = (double) lut_r / maxLutSizem1;
                    selectionBrightness.g = (double) lut_g / maxLutSizem1;
                    selectionBrightness.b = (double) lut_b / maxLutSizem1;

                    // get the selection colour in terms of a lut with maxLutSize across
                    whiteSelection.apply(selectionBrightness);

                    // now add it to the composite lut
                    olderValue = carriageSelections.get(lut_r, lut_g, lut_b);
                    if ((selectionBrightness.r > olderValue.r) || (selectionBrightness.g > olderValue.g) || (selectionBrightness.b > olderValue.b)) {
                        te.set(selectionBrightness);
                        carriageSelections.set(lut_r, lut_g, lut_b, te);
                    }
                }

    }

//     carriageSelections.print();

    /* calculate the accumulation of all the carriage sums. From the first until the
     * current lut carriage
     */

    Pixel colour;
    for (int carriageNo=0; carriageNo<=selectedCarriage; carriageNo++)
        for (int lut_r=0; lut_r<MainWindow::lutTrain.maxLutSize; lut_r++)
            for (int lut_g=0; lut_g<MainWindow::lutTrain.maxLutSize; lut_g++)
                for (int lut_b=0; lut_b<MainWindow::lutTrain.maxLutSize; lut_b++) {
                    TableElement &accumValue = accumulateSum.get(lut_r, lut_g, lut_b);
                    colour.r = accumValue.r;
                    colour.g = accumValue.g;
                    colour.b = accumValue.b;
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
                    MainWindow::lutTrain.applySum(carriageNo, colour);
                    accumValue.set(colour);
                }

    /* if the previous sum luts do a big contrast boost, you can end up "missing" the selections
     * in the carriageSelections lut. Since stepping one by one througn the accumulateSum lut
     * can make big steps in the resulting colour. The solution is to use a more detailed lut
     * when putting it all together. The same size of the composite lut works well.
     */

    double compSteps = 1.0 / (double) (MainWindow::lutTrain.compositeLutSize-1);
    for (int lut_r=0; lut_r<MainWindow::lutTrain.compositeLutSize; lut_r++)
        for (int lut_g=0; lut_g<MainWindow::lutTrain.compositeLutSize; lut_g++)
            for (int lut_b=0; lut_b<MainWindow::lutTrain.compositeLutSize; lut_b++) {

                colour.r = (double) lut_r * compSteps;
                colour.g = (double) lut_g * compSteps;
                colour.b = (double) lut_b * compSteps;

                accumulateSum.apply(colour);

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

                carriageSelections.apply(colour);

                te.set(colour);
                allSelections.set(lut_r, lut_g, lut_b, te);
            }

    //    allSelections.print();
    applyLut(allSelections);

    drawGraph();
}

/*
 * a faster, more binary version of show selection.
 * */
void PictureThreadWorker::showSelection() {
    TableElement on, te;

    /* make a lut that highlights the users selection */
    on.r = 1.0;
    on.g = 1.0;
    on.b = 1.0;
    on.assigned = true;

    Lut accumulateSum(MainWindow::lutTrain.maxLutSize, 1.0);
    accumulateSum.identity();
    Lut allSelections(MainWindow::lutTrain.compositeLutSize, 1.0);
    allSelections.setZero();

    if (MainWindow::selectionList.getSize() == 0)
        return;

    // selections can only be in one lut. use the carriage from the first selected colour
    int selectedCarriage = MainWindow::selectionList.getSelection(0).carriage;
    int selectedLut = MainWindow::selectionList.getSelection(0).position;
    int selectedLutSize = MainWindow::lutTrain.lutSize(selectedCarriage, selectedLut);

    Lut carriageSelections(selectedLutSize, 1.0);
    carriageSelections.setZero();


    // make a composite white on black lut representing the selections (in this carriage)
    for (int selectionPos=0; selectionPos<MainWindow::selectionList.getSize(); selectionPos++) {
        const TrainCoordinate &tc = MainWindow::selectionList.getSelection(selectionPos);

        if ((tc.carriage != selectedCarriage) || (tc.position != selectedLut))
            continue;

        // make a lut with the selection colour pure white
        carriageSelections.set(tc.red, tc.green, tc.blue, on);
    }

//     carriageSelections.print();

    /* calculate the accumulation of all the carriage sums. From the first until the
     * current lut carriage
     */

    Pixel colour;
    for (int carriageNo=0; carriageNo<=selectedCarriage; carriageNo++)
        for (int lut_r=0; lut_r<MainWindow::lutTrain.maxLutSize; lut_r++)
            for (int lut_g=0; lut_g<MainWindow::lutTrain.maxLutSize; lut_g++)
                for (int lut_b=0; lut_b<MainWindow::lutTrain.maxLutSize; lut_b++) {
                    TableElement &accumValue = accumulateSum.get(lut_r, lut_g, lut_b);
                    colour.r = accumValue.r;
                    colour.g = accumValue.g;
                    colour.b = accumValue.b;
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
                    MainWindow::lutTrain.applySum(carriageNo, colour);
                    accumValue.set(colour);
                }

    /* if the previous sum luts do a big contrast boost, you can end up "missing" the selections
     * in the carriageSelections lut. Since stepping one by one througn the accumulateSum lut
     * can make big steps in the resulting colour. The solution is to use a more detailed lut
     * when putting it all together. The same size of the composite lut works well.
     */

    double compSteps = 1.0 / (double) (MainWindow::lutTrain.compositeLutSize-1);
    for (int lut_r=0; lut_r<MainWindow::lutTrain.compositeLutSize; lut_r++)
        for (int lut_g=0; lut_g<MainWindow::lutTrain.compositeLutSize; lut_g++)
            for (int lut_b=0; lut_b<MainWindow::lutTrain.compositeLutSize; lut_b++) {

                colour.r = (double) lut_r * compSteps;
                colour.g = (double) lut_g * compSteps;
                colour.b = (double) lut_b * compSteps;

                accumulateSum.apply(colour);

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

                carriageSelections.apply(colour);

                te.set(colour);
                allSelections.set(lut_r, lut_g, lut_b, te);
            }

    //    allSelections.print();
    applyLut(allSelections);

    drawGraph();
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
void PictureThreadWorker::handleLutTrainChangedViaSelection() {
    qDebug() << "handleLutTrainChangedViaSelection. updating.... Thread ID:" << QThread::currentThread()->currentThreadId();
    currentJob = UPDATING_LUTS;
    QVector<int> carriageList;

    for (int selectionPos=0; selectionPos<MainWindow::selectionList.getSize(); selectionPos++) {
        TrainCoordinate tc = MainWindow::selectionList.getSelection(selectionPos);
        if (!carriageList.contains(tc.carriage))
            carriageList.append(tc.carriage);
    }

    MainWindow::lutTrain.lutChanged(carriageList);

    drawGraph();

    emit lutTrainChangedSignal();

    currentJob = IDLE;
    qDebug() << "done updating lut";
}

void PictureThreadWorker::handleLutTrainLutChanged(QVector<int> carriageList) {
    qDebug() << "handleLutTrainLutChanged. updating.... Thread ID:" << QThread::currentThread()->currentThreadId();
    currentJob = UPDATING_LUTS;

    MainWindow::lutTrain.lutChanged(carriageList);

    drawGraph();

    currentJob = IDLE;
    qDebug() << "done updating lut";
}

void PictureThreadWorker::drawGraph() {
    Pixel pixel;
    double along;
    int y;
    uint ink;

    if (graphWidth == -1)
        return;

    int graphHeightm1 = graphHeight - 1;

    Lut lut = MainWindow::lutTrain.getCompositeLut();

    if ((graphImage.width() != graphWidth) || (graphImage.height() != graphHeight))
        graphImage = QImage(graphWidth, graphHeight, QImage::Format_ARGB32);
    graphImage.fill(0xFF000000);

//    do {
        if (MainWindow::selectionList.getSize() == 0)
            return; //break;

        TrainCoordinate tc = MainWindow::selectionList.getSelection(0);
//        double sizem1 = MainWindow::lutTrain.lutSize(tc.carriage, tc.position)-1;
        TableElement te = MainWindow::lutTrain.getTableElement(tc);

        if (te.r < 0)
            te.r = 0;
        if (te.r > 1)
            te.r = 1;
        if (te.g < 0)
            te.g = 0;
        if (te.g > 1)
            te.g = 1;
        if (te.b < 0)
            te.b = 0;
        if (te.b > 1)
            te.b = 1;

        for (int x=0; x<graphWidth; x++) {
            along = (double) x / (double) (graphWidth-1);
            pixel.r = along;// * topR;
            pixel.g = along;// * topG;
            pixel.b = along;// * topB;

            lut.apply(pixel);
/*
            if ((pixel.r < 0) || (pixel.r > 1) ||
                (pixel.g < 0) || (pixel.g > 1) ||
                (pixel.b < 0) || (pixel.b > 1))
                continue;
*/
            y = graphHeightm1 - (int) (pixel.r  * (double) graphHeightm1);
            if ((y >= 0) && (y <= graphHeightm1)) {
                ink = graphImage.pixel(x, y) | 0xFFFF0000;
                graphImage.setPixel(x, y, ink);
            }

            y = graphHeightm1 - (int) (pixel.g  * (double) graphHeightm1);
            if ((y >= 0) && (y <= graphHeightm1)) {
                ink = graphImage.pixel(x, y) | 0xFF00FF00;
                graphImage.setPixel(x, y, ink);
            }

            y = graphHeightm1 - (int) (pixel.b  * (double) graphHeightm1);
            if ((y >= 0) && (y <= graphHeightm1)) {
                ink = graphImage.pixel(x, y) | 0xFF0000FF;
                graphImage.setPixel(x, y, ink);
            }
        }
  //  } while (false); // just making use of breaks

    emit graphPictureReadySignal(&graphImage);
}

void PictureThreadWorker::handleNewGraphSize(int width, int height) {
    graphWidth = width;
    graphHeight = height;
}

void PictureThreadWorker::drawWaveform() {
    uint ink;

    if (waveformWidth == -1)
        return;

    if ((waveformImage.width() != waveformWidth) || (waveformImage.height() != waveformHeight))
        waveformImage = QImage(waveformWidth, waveformHeight, QImage::Format_ARGB32);
    waveformImage.fill(0xFF000000);

    if (currentPicture == -1) {
        emit waveformPictureReadySignal(&waveformImage);
        return;
    }

    QImage *pImage = &processedPictureList[currentPicture];

    int imageWidth = pImage->width();
    int imageHeight = pImage->height();
    double wavey;
    int ix, imageTop = waveformHeight-1, wy;

    double widthReducer = (double) waveformWidth / (double) imageWidth;
    double heightReducer = (double) imageTop / 255.0;

    for (int iy=0; iy<imageHeight; iy+=8) {
        if (leaveWhenYouCan) {
            leaveWhenYouCan = false;
            currentJob = IDLE;
            qDebug() << "ask to leave drawing waveform";
            return;
        }

        for (int wx=0; wx<waveformWidth; wx++) {
            ix = (int) ((double) wx / widthReducer);

            wavey = (double) ((pImage->pixel(ix, iy) >> 16) & 0xFF) * heightReducer;
            wy = imageTop-(int) wavey;
            Q_ASSERT(wavey <= (double) imageTop);
            ink = waveformImage.pixel(wx, wy);
            ink |= 0xFFFF0000;
            waveformImage.setPixel(wx, wy, ink);

            wavey = (double) ((pImage->pixel(ix, iy) >>  8) & 0xFF) * heightReducer;
            wy = imageTop-(int) wavey;
            Q_ASSERT(wavey <= (double) imageTop);
            ink = waveformImage.pixel(wx, wy);
            ink |= 0xFF00FF00;
            waveformImage.setPixel(wx, wy, ink);

            wavey = (double) ((pImage->pixel(ix, iy)      ) & 0xFF) * heightReducer;
            wy = imageTop-(int) wavey;
            Q_ASSERT(wavey <= (double) imageTop);
            ink = waveformImage.pixel(wx, wy);
            ink |= 0xFF0000FF;
            waveformImage.setPixel(wx, wy, ink);
        }
    }

    emit waveformPictureReadySignal(&waveformImage);
}

void PictureThreadWorker::handleNewWaveformSize(int width, int height) {
    waveformWidth = width;
    waveformHeight = height;
}

void PictureThreadWorker::handlePrevImage() {
    if (currentPicture == -1)
        return;

    if (--currentPicture == -1)
        currentPicture = processedPictureList.size()-1;

    show(currentPicture);
    drawWaveform();
    drawGraph();
}

void PictureThreadWorker::handleNextImage() {
    if (currentPicture == -1)
        return;

    if (++currentPicture == processedPictureList.size())
        currentPicture = 0;

    show(currentPicture);
    drawWaveform();
    drawGraph();
}

void PictureThreadWorker::handleCloseImage() {
    if (currentPicture == -1)
        return;

    close(currentPicture);

    drawWaveform();
    drawGraph();
}
