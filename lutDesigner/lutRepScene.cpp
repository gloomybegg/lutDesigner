#include "lutRepScene.h"
#include "cmath"
#include <QDebug>
#include <QThread>
#include <QKeyEvent>
#include "mainwindow.h"
#include "pictureview.h"
#include "selectionlist.h"
#include "newlutdialog.h"
#include <QMessageBox>

LutRepScene::LutRepScene(QObject *parent) :
    QGraphicsScene(parent) {
    installEventFilter(this);
    colourPreviewShown = false;

    setBackgroundBrush(Qt::black);
}

int LutRepScene::currentLutPosition() {
    return lutPosition;
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
bool LutRepScene::nearlyZero(double number) {
    return fabs(number) < 0.000001;
}

bool LutRepScene::nearlyTheSame(double a, double b) {
    return fabs(a-b) < 0.000001;
}

/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */

void LutRepScene::draw() {	
    int size = MainWindow::lutTrain.lutSize(carriagePosition, lutPosition);

    double expander = (double) (size-1);
    double steps = 1.0 / expander;
    qreal green = (double)  depth / expander;
    // protect against slight floating point errors
    if (green > 1.0)
        green = 1.0;

    qreal patchWidth =  (width()-2.0) / (qreal) size;
    qreal patchHeight = (height()-2.0) / (qreal) size;
    qreal topx = sceneRect().left();
    qreal topy = sceneRect().top();
    qreal patchX, patchY, offset;
    qreal inchWidth = patchWidth / 10.0;
    qreal inchHeight = patchHeight / 10.0;

    clear();


    TrainLut currentLut(carriagePosition, lutPosition);

    pEnabledCheckbox->setChecked(MainWindow::lutTrain.getEnabled(currentLut));
    pLockedCheckbox->setChecked(MainWindow::lutTrain.getLocked(currentLut));
    emit setDescriptionTextSignal(MainWindow::lutTrain.getDescription(currentLut));
    emit setDescriptionEnabledSignal(!pLockedCheckbox->isChecked());

    if (size > maxDrawableLut) {
        qreal widthm1 = width()-1.0;
        qreal heightm1 = height()-1.0;
        QImage img(width(), height(), QImage::Format_RGB32);
        uint rgb24;
        for (int iy=0; iy<height(); iy++)
            for (int ix=0; ix<width(); ix++) {
                rgb24 = ((int) (255.0 * (qreal) ix / widthm1) << 16) +
                        ((int) (255.0 * green) << 8) +
                        ((int) (255.0 * (qreal) iy / heightm1));
                img.setPixel(ix, iy, rgb24);
            }

        addPixmap(QPixmap::fromImage(img));
        return;
    }


    QColor colour;
    QPen penNormal, penOnBlack, *pen;
    QColor colourOnBlack(100, 100, 100);
    penOnBlack.setColor(colourOnBlack);
    colour.setRgbF(0, 0, 0);
    QBrush blackBrush(colour);

    TrainCoordinate current;
    current.green = depth;
    current.position = lutPosition;
    current.carriage = carriagePosition;
    current.blue = 0;

    bool itsDark;
    for (double blue=0; blue<=1.0001; blue+=steps) {
        patchY = topy + (qreal) (blue*patchHeight*expander);
        current.red = 0;

        for (double red=0; red <=1.0001; red+=steps) {
            itsDark = (blue<=0.2) && (green<=0.2) && (red<=0.2);

            if (MainWindow::selectionList.alreadySelected(current)) {
                offset = patchWidth / 5;
                if (itsDark)
                    pen = &penOnBlack;
                else
                    pen = &penNormal;
            } else {
                offset = 0;
                pen = &penNormal;
            }

            // protect against slight floating point errors
            if (red > 1.0)
                red = 1.0;
            if (blue > 1.0)
                blue = 1.0;

            colour.setRgbF(red, green, blue);
            QBrush brush(colour);

            patchX = topx + (qreal) (red*patchWidth*expander);

            addRect(patchX + offset,
                    patchY + offset,
                    (qreal) patchWidth-1 - offset*2,
                    (qreal) patchHeight-1 - offset*2, *pen, brush);

            TableElement te = MainWindow::lutTrain.getTableElement(current);
            //                qDebug() << redIndex << " " << blueIndex;
            //                qDebug() << ((double) redIndex / expander) << " == " << te.r << "?";
            //                qDebug() << green << " == " << te.g << "?";
            //                qDebug() << ((double) blueIndex / expander) << " == " << te.b << "?";
            if (itsDark)
                pen = &penOnBlack;
            else
                pen = &penNormal;

            if (!LutRepScene::nearlyTheSame((double) current.red / expander, te.r) ||
                    !LutRepScene::nearlyTheSame(green, te.g) ||
                    !LutRepScene::nearlyTheSame((double) current.blue / expander, te.b))
                addEllipse(patchX + offset + inchWidth,
                           patchY + offset + inchHeight,
                           inchWidth,
                           inchHeight, *pen, blackBrush);
            current.red++;
        }
        current.blue++;
    }
}

void LutRepScene::setLabelToColour(QLabel *label) {
    pLabel = label;
}

void LutRepScene::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent) {
    TrainCoordinate lastPressedCoord;

    QPointF pt = mouseEvent->scenePos();
    if ((pt.x() >= width()) || (pt.x() < 0) || (pt.y() >= height()) || (pt.y() < 0))
        return;

    TrainLut tl(carriagePosition, lutPosition);

    if (MainWindow::lutTrain.getLocked(tl))
        return;

    lastPressedCoord.carriage = carriagePosition;
    lastPressedCoord.position = lutPosition;

    int lutSize = MainWindow::lutTrain.lutSize(tl);
/*    if (lutSize > maxDrawableLut) {
        return;
    }
*/
    // 0 <= value < 1
    double dRed = pt.x() / width();
    double dBlue = pt.y() / height();
    // 0 <= value <= 1
    double dGreen = (double) depth / (double) (lutSize-1);

    // just a precaution, as we can't have values of 1, the maths doesn't work below
    Q_ASSERT(dRed < 1.0);
    Q_ASSERT(dBlue < 1.0);

    dRed = floor(dRed * (double) lutSize);
    dBlue = floor(dBlue * (double) lutSize);

    lastPressedCoord.red = (int) dRed;
    lastPressedCoord.green = depth;
    lastPressedCoord.blue = (int) dBlue;

    // now these will be 0 <= value <= 1
    dRed = dRed / (double) (lutSize-1);
    dBlue = dBlue / (double) (lutSize-1);

    pLabel->setAutoFillBackground(true); //# This is important!!
    QString values;
    values.sprintf("QLabel { background-color: rgb(%d, %d, %d); }", (int) (255*dRed), (int) (255*dGreen), (int) (255*dBlue));
    pLabel->setStyleSheet(values);

    emit updateLutPreviewLabel(lastPressedCoord);

    emit stopApplyLutsSignal();
    qDebug() << "sending request to handle press. Thread ID:" << QThread::currentThread()->currentThreadId();
    emit colourPressedSignal(lastPressedCoord);
    qDebug() << "request to handle press sent";
    colourPreviewShown = true;
}

bool LutRepScene::isValid(TrainCoordinate &tc) {
    if ((tc.carriage < 0) || (tc.carriage >= MainWindow::lutTrain.carriagesCount()))
        return false;

    if ((tc.position < 0) || (tc.position >= MainWindow::lutTrain.carriageSize(tc.carriage)))
        return false;

    int size = MainWindow::lutTrain.lutSize(tc.carriage, tc.position);
    if ((tc.red < 0) || (tc.red >= size))
        return false;

    if ((tc.green < 0) || (tc.green >= size))
        return false;

    if ((tc.blue < 0) || (tc.blue >= size))
        return false;

    return true;
}

bool LutRepScene::eventFilter(QObject *, QEvent *event) {
    if ((event->type() == QEvent::Leave) && colourPreviewShown) {
        qDebug() << "Mouse left the scene";
        colourPreviewShown = false;
        emit showCurrentProcessedSignal();
    }

    if ((event->type() == QEvent::Enter) && !colourPreviewShown) {
        qDebug() << "Mouse in the scene";
        colourPreviewShown = true;
        emit emitChangedSelections();
    }

    return false; // allow further processing of this event
}

void LutRepScene::handleLutTrainChanged() {
    draw();
}

void LutRepScene::handleSelectionChanged() {
    draw();
}

void LutRepScene::handleEqualValueRelease() {
    TrainLut tl(carriagePosition, lutPosition);

    if (MainWindow::lutTrain.getLocked(tl))
        return;
    if (MainWindow::selectionList.getSize() == 0)
        return;

    qDebug() << "in handleEqualValueRelease()";
    QList<TrainCoordinate> tempSelection;

    const TrainCoordinate selection = MainWindow::selectionList.getSelection(0);

    int size = MainWindow::lutTrain.lutSize(selection.carriage, selection.position);
/*    if (size > maxDrawableLut) {
        return;
    }
*/
    double selectionDistance = sqrt((selection.red*selection.red) + (selection.green*selection.green) + (selection.blue*selection.blue));

	double selectionDistanceMin = floor(selectionDistance);
    double selectionDistanceMax = ceil(selectionDistance);
	if (selectionDistanceMin == selectionDistanceMax)
		// we're interested in the range of distances.
		// if both are 1 for example, we're interested in 1 to 2
		selectionDistanceMax++;
	double distance;

    for (int ix_r=0; ix_r<size; ix_r++)
        for (int ix_g=0; ix_g<size; ix_g++)
            for (int ix_b=0; ix_b<size; ix_b++) {
                //              qDebug() << ix_r << ", " << ix_g << ", " << ix_b << ": " << (ix_r + ix_g + ix_b);
	distance = sqrt((ix_r*ix_r) + (ix_g*ix_g) + (ix_b*ix_b));
	if ((distance >= selectionDistanceMin) && (distance < selectionDistanceMax)) {
                    TrainCoordinate newSelection;

                    newSelection.red = ix_r;
                    newSelection.green = ix_g;
                    newSelection.blue = ix_b;
                    newSelection.carriage = selection.carriage;
                    newSelection.position = selection.position;

                    // make sure the orginial selected element is first on the list. This make sure that the graph and other GUI
                    // elements use the orginal selected element
                    if ((newSelection.red == selection.red) && (newSelection.green == selection.green) && (newSelection.blue == selection.blue) && (tempSelection.size() > 0)) {
                        newSelection = tempSelection[0];
                        tempSelection[0] = selection;
                    }

                    tempSelection.append(newSelection);
                    //                 qDebug() << "added " << newSelection.red << ", " << newSelection.green << ", " << newSelection.blue;
                }
            }

    colourPreviewShown = true;
    MainWindow::selectionList.setSelection(tempSelection);
    emit newSelectionSignal();
    qDebug() << "leaving handleEqualValueRelease()";
}

// returns 0.0 <= saturation <= 1.0
double LutRepScene::getSaturation(Pixel rgbColour) {
 double min = rgbColour.r < rgbColour.g ? rgbColour.r : rgbColour.g;
  min = min  < rgbColour.b ? min  : rgbColour.b;

    double max = rgbColour.r > rgbColour.g ? rgbColour.r : rgbColour.g;
    max = max  > rgbColour.b ? max  : rgbColour.b;

    double delta = max - min;
    if (delta < 0.00001)
        return 0.0;
    
    if( max > 0.0 ) // NOTE: if Max is == 0, this divide would cause a crash
        return (delta / max);                  // s
   
     // if max is 0, then r = g = b = 0              
     // s = 0
     // its now undefined
     return 0.0;
}

void LutRepScene::handleEqualSatRelease() {
    TrainLut tl(carriagePosition, lutPosition);
    if (MainWindow::lutTrain.getLocked(tl))
        return;
    if (MainWindow::selectionList.getSize() == 0)
        return;

    QList<TrainCoordinate> tempSelection;

    const TrainCoordinate selection = MainWindow::selectionList.getSelection(0);
    int size = MainWindow::lutTrain.lutSize(selection.carriage, selection.position);
/*    if (size > maxDrawableLut) {
        return;
    }
 */   double sizem1 = size-1;
    Pixel targetColour, currentColour;
    targetColour.r = (double) selection.red / sizem1;
    targetColour.g = (double) selection.green / sizem1;
    targetColour.b = (double) selection.blue /sizem1;
    double targetSatuation = getSaturation (targetColour) * sizem1;
    //    qDebug() << "distance:" << distance;
    double saturation, targetSatuationMin, targetSatuationMax;
    targetSatuationMin = floor(targetSatuation);
    targetSatuationMax = ceil(targetSatuation);
    if (targetSatuationMin == targetSatuationMax)
	targetSatuationMax++;

    for (int ix_r=0; ix_r<size; ix_r++)
        for (int ix_g=0; ix_g<size; ix_g++)
            for (int ix_b=0; ix_b<size; ix_b++) {
                //              qDebug() << ix_r << ", " << ix_g << ", " << ix_b << ": " << (ix_r + ix_g + ix_b);
	    currentColour.r = (double) ix_r / sizem1;
	    currentColour.g = (double) ix_g / sizem1;
	    currentColour.b = (double) ix_b /sizem1;
        saturation = getSaturation (currentColour) * sizem1;

                if ((saturation >= targetSatuationMin) && (saturation < targetSatuationMax)) {
                    TrainCoordinate newSelection;

                    newSelection.red = ix_r;
                    newSelection.green = ix_g;
                    newSelection.blue = ix_b;
                    newSelection.carriage = selection.carriage;
                    newSelection.position = selection.position;

                    // make sure the orginial selected element is first on the list. This make sure that the graph and other GUI
                    // elements use the orginal selected element
                    if ((newSelection.red == selection.red) && (newSelection.green == selection.green) && (newSelection.blue == selection.blue) && (tempSelection.size() > 0)) {
                        newSelection = tempSelection[0];
                        tempSelection[0] = selection;
                    }

                    tempSelection.append(newSelection);
                    //                 qDebug() << "added " << newSelection.red << ", " << newSelection.green << ", " << newSelection.blue;
                }
            }

    colourPreviewShown = true;
    MainWindow::selectionList.setSelection(tempSelection);
    emit newSelectionSignal();
}

void LutRepScene::handleAllRelease() {
    TrainLut tl(carriagePosition, lutPosition);
    if (MainWindow::lutTrain.getLocked(tl))
        return;

    QList<TrainCoordinate> tempSelection;

    int lutSize = MainWindow::lutTrain.lutSize(carriagePosition, lutPosition);
    if (lutSize > maxDrawableLut) {
        return;
    }

    for (int ix_r=0; ix_r<lutSize; ix_r++)
        for (int ix_g=0; ix_g<lutSize; ix_g++)
            for (int ix_b=0; ix_b<lutSize; ix_b++) {
                TrainCoordinate newSelection;

                newSelection.red = ix_r;
                newSelection.green = ix_g;
                newSelection.blue = ix_b;
                newSelection.carriage = carriagePosition;
                newSelection.position = lutPosition;

                tempSelection.append(newSelection);
            }

    // put the white selection at the front as the front one gets shown as a graph
    TrainCoordinate swap = tempSelection[0];
    tempSelection[0] = tempSelection[tempSelection.size()-1];
    tempSelection[tempSelection.size()-1] = swap;

    colourPreviewShown = true;
    MainWindow::selectionList.setSelection(tempSelection);
    emit newSelectionSignal();
}

// user wants a sample of a colour on the main image. select the relevant entries in the lut
void LutRepScene::handleColourOnPreviewPressed(int red, int green, int blue) {
    TrainLut tl(carriagePosition, lutPosition);
    if (MainWindow::lutTrain.getLocked(tl))
        return;

    QList<TrainCoordinate> tempSelection;

    if (MainWindow::shiftPressed)
        MainWindow::selectionList.getCopy(&tempSelection);

    Pixel colour;
    colour.r = (double) red / 255.0;
    colour.g = (double) green / 255.0;
    colour.b = (double) blue / 255.0;

    for (int ix=0; ix<carriagePosition; ix++) {
        MainWindow::lutTrain.applySum(ix, colour);
        qDebug() << "carriage " << ix << " : rgb " << colour.r << " " << colour.g << " " << colour.b;
    }

    double sizem1 = MainWindow::lutTrain.lutSize(carriagePosition, lutPosition) - 1;

    double dRed = colour.r * sizem1;
    double dGreen = colour.g * sizem1;
    double dBlue = colour.b * sizem1;

    int lowerR = (int) floor(dRed);
    int highR = (int) ceil(dRed);
    int lowerG = (int) floor(dGreen);
    int highG = (int) ceil(dGreen);
    int lowerB = (int) floor(dBlue);
    int highB = (int) ceil(dBlue);

    TrainCoordinate newSelection;

    newSelection.red = lowerR;
    newSelection.green = lowerG;
    newSelection.blue = lowerB;
    newSelection.carriage = carriagePosition;
    newSelection.position = lutPosition;

    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    newSelection.red = highR;
    newSelection.green = lowerG;
    newSelection.blue = lowerB;
    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    newSelection.red = lowerR;
    newSelection.green = highG;
    newSelection.blue = lowerB;
    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    newSelection.red = highR;
    newSelection.green = highG;
    newSelection.blue = lowerB;
    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    newSelection.red = lowerR;
    newSelection.green = lowerG;
    newSelection.blue = highB;
    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    newSelection.red = highR;
    newSelection.green = lowerG;
    newSelection.blue = highB;
    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    newSelection.red = lowerR;
    newSelection.green = highG;
    newSelection.blue = highB;
    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    newSelection.red = highR;
    newSelection.green = highG;
    newSelection.blue = highB;
    if (!SelectionList::alreadySelected(newSelection, tempSelection))
        tempSelection.append(newSelection);

    colourPreviewShown = true;
    MainWindow::selectionList.setSelection(tempSelection);
    emit newSelectionSignal();

}

void LutRepScene::handleResetButton() {
    TrainLut tl(carriagePosition, lutPosition);
    if (MainWindow::lutTrain.getLocked(tl))
        return;

    if (MainWindow::selectionList.getSize() == 0)
        return;

    TableElement te;
    double squeeze;

    for (int selectionListPos=0; selectionListPos<MainWindow::selectionList.getSize();selectionListPos++) {
        TrainCoordinate selection = MainWindow::selectionList.getSelection(selectionListPos);

        squeeze = (double) (MainWindow::lutTrain.lutSize(selection.carriage, selection.position)-1);
        te.r = (double) selection.red / squeeze;
        te.g = (double) selection.green / squeeze;
        te.b = (double) selection.blue / squeeze;

        MainWindow::lutTrain.setTableElement(selection, te);

        if (selectionListPos == 0) {
            emit updateLutPreviewLabel(selection);
        }
    }

    emit stopApplyLutsSignal();
    emit lutChangedViaSelectionSignal();
    emit showCurrentProcessedSignal();
}

void LutRepScene::handleLutEnabled(bool enabled) {
    TrainLut tl(carriagePosition, lutPosition);
    if (MainWindow::lutTrain.getEnabled(tl) == enabled)
        return;

    MainWindow::lutTrain.setEnabled(tl, enabled);

    QVector<int> carriageNoAsList;
    carriageNoAsList.append(carriagePosition);

    emit stopApplyLutsSignal();
    emit lutChangedSignal(carriageNoAsList);
    emit showCurrentProcessedSignal();
}

// called from CDL dialog to redraw everything
void LutRepScene::handleLutChangedUpdateAll() {
    draw();

    emit stopApplyLutsSignal();

    QVector<int> carriageNoAsList;
    carriageNoAsList.append(carriagePosition);

    emit lutChangedSignal(carriageNoAsList);
    emit showCurrentProcessedSignal();
}

void LutRepScene::handleLutLock(bool locked) {
    TrainLut tl(carriagePosition, lutPosition);

    MainWindow::lutTrain.setLocked(tl, locked);
    emit setDescriptionEnabledSignal(!locked);
}

void LutRepScene::handleDescriptionChanged(QString desc) {
    TrainLut tl(carriagePosition, lutPosition);

    MainWindow::lutTrain.setDescription(tl, desc);
}

void LutRepScene::checkLutAndDepthValidValues() {
    int carriageMax = MainWindow::lutTrain.carriagesCount();
    if (carriagePosition < 0) {
        carriagePosition = 0;
        pCarriagePositionSpinBox->setValue(carriagePosition);
    }
    if (carriagePosition >= carriageMax) {
        carriagePosition = carriageMax-1;
        pCarriagePositionSpinBox->setValue(carriagePosition);
    }
    pCarriagePositionSpinBox->setMaximum(carriageMax-1);

    int lutMax = MainWindow::lutTrain.carriageSize(carriagePosition);
    if (lutPosition < 0) {
        lutPosition = 0;
        pLutPositionSpinBox->setValue(lutPosition);
    }
    if (lutPosition >= lutMax) {
        lutPosition = lutMax-1;
        pLutPositionSpinBox->setValue(lutPosition);
    }
    pLutPositionSpinBox->setMaximum(lutMax-1);

    int depthMax = MainWindow::lutTrain.lutSize(carriagePosition, lutPosition);
    if (depth < 0) {
        depth = 0;
        pDepthSlider->setValue(depth);
    }
    if (depth >= depthMax) {
        depth = depthMax-1;
        pDepthSlider->setValue(depth);
    }
    pDepthSlider->setMaximum(depthMax-1);
}

void LutRepScene::handleAddLutButton() {
    NewLutDialog dialog;

    dialog.pNewLutSpinBox->setMaximum(MainWindow::lutTrain.maxLutSize);

    if (dialog.exec() != QDialog::Accepted)
        return;

    emit stopApplyLutsSignal();

    TrainLut tl(carriagePosition, lutPosition);
    MainWindow::lutTrain.addLut(tl, dialog.getLutSize());

    MainWindow::selectionList.clear();

    checkLutAndDepthValidValues();
    draw();
}

void LutRepScene::handleRmLutButton() {
    if (MainWindow::lutTrain.carriageSize(carriagePosition) <= 1)
        return;

    TrainLut tl(carriagePosition, lutPosition);
    if (MainWindow::lutTrain.getLocked(tl))
        return;

    QMessageBox msgBox;
    msgBox.setText("Remove a lut.");
    msgBox.setInformativeText("Can not be undone. Do you want to remove the lut?");
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Cancel);
    msgBox.setIcon(QMessageBox::Warning);

    if (msgBox.exec() != QMessageBox::Ok)
        return;

    MainWindow::lutTrain.removeLut(tl);

    MainWindow::selectionList.clear();

    checkLutAndDepthValidValues();
    draw();

    emit stopApplyLutsSignal();
    QVector<int> carriagePositionAsList;
    carriagePositionAsList.append(carriagePosition);
    emit lutChangedSignal(carriagePositionAsList);
    emit showCurrentProcessedSignal();
}

void LutRepScene::handleAddCarriageButton() {
    emit stopApplyLutsSignal();

    MainWindow::lutTrain.addCarriage(carriagePosition);

    MainWindow::selectionList.clear();

    checkLutAndDepthValidValues();
    draw();
}

void LutRepScene::handleRmCarriageButton() {
    if (MainWindow::lutTrain.carriagesCount() <= 1)
        return;

    QMessageBox msgBox;
    msgBox.setText("Remove a carriage.");
    msgBox.setInformativeText("Can not be undone. Do you want to remove the lut carriage?");
    msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setDefaultButton(QMessageBox::Cancel);
    msgBox.setIcon(QMessageBox::Warning);

    if (msgBox.exec() != QMessageBox::Ok)
        return;

    MainWindow::lutTrain.removeCarriage(carriagePosition);

    MainWindow::selectionList.clear();

    checkLutAndDepthValidValues();
    draw();

    emit stopApplyLutsSignal();
    QVector<int> carriagePositionAsList;
    carriagePositionAsList.append(carriagePosition);
    emit lutChangedSignal(carriagePositionAsList);
    emit showCurrentProcessedSignal();
}

void LutRepScene::handleCheckeredSelection(int checkWidth) {
    MainWindow::selectionList.clear();
    TrainCoordinate tc;

    int lutSize = MainWindow::lutTrain.lutSize(carriagePosition, lutPosition);

    int checkBit = pow(2, checkWidth-1);

    bool selectThisOne;
    for (int red=0; red<lutSize; red++)
        for (int green=0; green<lutSize; green++)
            for (int blue=0; blue<lutSize; blue++) {
                selectThisOne = false;

                if (red & checkBit)
                    if (green & checkBit) {
                        if (blue & checkBit)
                            selectThisOne = true;
                    } else {
                        if (!(blue & checkBit))
                            selectThisOne = true;
                    }
                else
                    if (green & checkBit) {
                        if (!(blue & checkBit))
                            selectThisOne = true;
                    } else {
                        if (blue & checkBit)
                            selectThisOne = true;
                    }

                if (selectThisOne) {
                    tc.red = red;
                    tc.green = green;
                    tc.blue = blue;
                    tc.carriage = carriagePosition;
                    tc.position = lutPosition;

                    MainWindow::selectionList.appendSelection(tc);
                }

            }

    colourPreviewShown = true;
    emit newSelectionSignal();
}

