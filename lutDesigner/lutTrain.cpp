#include "lutTrain.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <QDebug>

//////////////////////////////////////////////////////////
/// \brief LutCarriage::LutCarriage
///
LutCarriage::LutCarriage() {
    initialiseCarriage();
}

void LutCarriage::initialiseCarriage() {
    Lut lutZero(2, 1.0);
    lutZero.identity();

    luts.clear();
    luts.append(lutZero);

    sum.initialiseLut(LutTrain::maxLutSize, 1.0);
    sum.identity();
}

/////////////////////////////////////////////////////////////
/// \brief LutTrain::LutTrain
///
LutTrain::LutTrain()
{
    pLock =  new QReadWriteLock();
    initialiseTrain();
    leaveWhenYouCan = false;
}

LutTrain::~LutTrain() {
    delete pLock;
}

LutTrain::LutTrain(const LutTrain &originial) {
    if (pLock == NULL)
        pLock = new QReadWriteLock();

    carriage = originial.carriage;
    compositeLut = originial.compositeLut;
}

LutTrain &LutTrain::operator==(const LutTrain &originial) {
    if (pLock == NULL)
        pLock = new QReadWriteLock();

    carriage = originial.carriage;
    compositeLut = originial.compositeLut;

    return *this;
}

void LutTrain::initialiseTrain() {
    carriage.resize(1);

    carriage[0].luts.resize(1);

    carriage[0].luts[0].initialiseLut(2, 1.0);
    carriage[0].luts[0].identity();
    carriage[0].luts[0].description = "";
    carriage[0].luts[0].enabled = true;
    carriage[0].luts[0].locked = false;

    compositeLut.initialiseLut(compositeLutSize, 1.0);
    compositeLut.identity();
}

void LutTrain::QImageToRaster(const QImage &from, Raster &to) {
    if ((from.format() != QImage::Format_ARGB32) &&
            (from.format() != QImage::Format_RGB32) &&
            (from.format() != QImage::Format_RGB888))
        throw "can not process images with given format";

    to.allocateRaster(from.width(), from.height());

    int fromPixel;
    for (int y=0; y<to.height; y++)
        for (int x=0; x<to.width; x++) {
            fromPixel = from.pixel(x, y) & 0xFFFFFF;
            to.data[x][y].r = (double) (fromPixel >> 16) / 255.0;
            to.data[x][y].g = (double) ((fromPixel >>  8) & 0xFF) / 255.0;
            to.data[x][y].b = (double) (fromPixel & 0xFF) / 255.0;
        }
}

void LutTrain::RasterToQImage(const Raster &from, QImage &to) {
    if ((to.format() != QImage::Format_ARGB32) &&
            (to.format() != QImage::Format_RGB32) &&
            (to.format() != QImage::Format_RGB888))
        throw "can not process images with given format";

    if ((from.width != to.width()) || (from.height != to.height()))
        throw "can not copy Raster to Image. Image is wrong size";

    Pixel pixel;
    for (int y=0; y<from.height; y++)
        for (int x=0; x<from.width; x++) {
            pixel = from.data[x][y];
            to.setPixel(x, y, 0xFF000000 +
                        ((int) (pixel.r * 255.0) << 16) +
                        ((int) (pixel.g * 255.0) <<  8) +
                        ((int) (pixel.b * 255.0)));
        }
}

TableElement LutTrain::getTableElement(TrainCoordinate &tc) {
    QReadLocker locker(pLock);

    if ((tc.carriage < 0) || (tc.carriage >= carriage.size()))
        throw "getTableElement given lut train carriage out of bounds";

    if ((tc.position < 0) || (tc.position >= carriage[tc.carriage].luts.size()))
        throw "getTableElement given lut train position out of bounds";

    return carriage[tc.carriage].luts[tc.position].get(tc.red, tc.green, tc.blue);
}

void LutTrain::setTableElement(const TrainCoordinate &tc, const TableElement &te) {
    QWriteLocker locker(pLock);

    if ((tc.carriage < 0) || (tc.carriage >= carriage.size()))
        throw "setTableElement given lut train carriage out of bounds";

    if ((tc.position < 0) || (tc.position >= carriage[tc.carriage].luts.size()))
        throw "setTableElement given lut train position out of bounds";

    carriage[tc.carriage].luts[tc.position].set(tc.red, tc.green, tc.blue, te);
}

int LutTrain::carriagesCount() {
    QReadLocker locker(pLock);

    return carriage.size();
}

int LutTrain::lutSize(TrainLut &tl) {
    QReadLocker locker(pLock);

    if ((tl.carriage < 0) || (tl.carriage >= carriage.size()))
        throw "lutSize given lut train carriage out of bounds";

    if ((tl.position < 0) || (tl.position >= carriage[tl.carriage].luts.size()))
        throw "lutSize given lut train position out of bounds";

    return carriage[tl.carriage].luts[tl.position].getSize();
}

int LutTrain::lutSize(int carriagePosition, int lutPosition) {
    if ((carriagePosition < 0) || (carriagePosition >= carriage.size()))
        throw "lutSize given lut train carriage out of bounds";

    if ((lutPosition < 0) || (lutPosition >= carriage[carriagePosition].luts.size()))
        throw "lutSize given lut train position out of bounds";

    return carriage[carriagePosition].luts[lutPosition].getSize();
}

int LutTrain::carriageSize(int carriagePosition) {
    QReadLocker locker(pLock);

    if ((carriagePosition < 0) || (carriagePosition >= carriage.size()))
        throw "carriageSize given carriage number out of bounds";

    return carriage[carriagePosition].luts.size();
}

int LutTrain::lutMax(TrainLut &tl) {
    QReadLocker locker(pLock);

    if ((tl.carriage < 0) || (tl.carriage >= carriage.size()))
        throw "lutSize given lut train carriage out of bounds";

    if ((tl.position < 0) || (tl.position >= carriage[tl.carriage].luts.size()))
        throw "lutSize given lut train position out of bounds";

    return carriage[tl.carriage].luts[tl.position].getMaxValue();
}

void LutTrain::lutChanged(QVector<int> &changedCarriageList) {
    QWriteLocker locker(pLock);

    sumAndCompNotFinished = true;
    leaveWhenYouCan = false;

    double steps, compSteps;
    Pixel thisLevelColour, colourToLookup, pixel;
    TableElement te;
    Lut *pLut;

    steps = 1.0 / (double) (maxLutSize-1);

    for (int lutr=0; lutr<maxLutSize; lutr++) {
        if (leaveWhenYouCan) {
            leaveWhenYouCan = false;
            qDebug() << "\tafter request, leaving lutChanged";
            return;
        }

        for (int lutg=0; lutg<maxLutSize; lutg++)
            for (int lutb=0; lutb<maxLutSize; lutb++) {
                colourToLookup.r = (double) lutr * steps;
                colourToLookup.g = (double) lutg * steps;
                colourToLookup.b = (double) lutb * steps;

                for (int changedListIndex=0; changedListIndex < changedCarriageList.size(); changedListIndex++) {
                    thisLevelColour = colourToLookup;

                    for (int ix=0; ix<carriage[changedCarriageList[changedListIndex]].luts.size(); ix++) {
                        pLut = &carriage[changedCarriageList[changedListIndex]].luts[ix];

                        if (pLut->enabled) {
                            pixel = colourToLookup;
                            pLut->apply(pixel);
                            thisLevelColour.r += pixel.r - colourToLookup.r;
                            thisLevelColour.g += pixel.g - colourToLookup.g;
                            thisLevelColour.b += pixel.b - colourToLookup.b;
                        }
                    }

                    te.set(thisLevelColour);
                    carriage[changedCarriageList[changedListIndex]].sum.set(lutr, lutg, lutb, te);
                }

        }
    }

    compositeLut.identity();

    compSteps = 1.0 / (double) (compositeLutSize-1);

    for (int lutr=0; lutr<compositeLutSize; lutr++) {
        if (leaveWhenYouCan) {
            leaveWhenYouCan = false;
            qDebug() << "\tafter request, leaving lutChanged";
            return;
        }

        for (int lutg=0; lutg<compositeLutSize; lutg++)
            for (int lutb=0; lutb<compositeLutSize; lutb++) {
                thisLevelColour.r = (double) lutr * compSteps;
                thisLevelColour.g = (double) lutg * compSteps;
                thisLevelColour.b = (double) lutb * compSteps;


                for (int carriageNo=0; carriageNo<carriage.size(); carriageNo++) {
                    if (thisLevelColour.r > 1.0)
                        thisLevelColour.r = 1.0;
                    if (thisLevelColour.r < 0.0)
                        thisLevelColour.r = 0.0;
                    if (thisLevelColour.g > 1.0)
                        thisLevelColour.g = 1.0;
                    if (thisLevelColour.g < 0.0)
                        thisLevelColour.g = 0.0;
                    if (thisLevelColour.b > 1.0)
                        thisLevelColour.b = 1.0;
                    if (thisLevelColour.b < 0.0)
                        thisLevelColour.b = 0.0;

                    carriage[carriageNo].sum.apply(thisLevelColour);
                }

                if (thisLevelColour.r > 1.0)
                    thisLevelColour.r = 1.0;
                if (thisLevelColour.r < 0.0)
                    thisLevelColour.r = 0.0;
                if (thisLevelColour.g > 1.0)
                    thisLevelColour.g = 1.0;
                if (thisLevelColour.g < 0.0)
                    thisLevelColour.g = 0.0;
                if (thisLevelColour.b > 1.0)
                    thisLevelColour.b = 1.0;
                if (thisLevelColour.b < 0.0)
                    thisLevelColour.b = 0.0;

                te.set(thisLevelColour);
                compositeLut.set(lutr, lutg, lutb, te);
            }
    }

    sumAndCompNotFinished = false;
}

Lut LutTrain::getCompositeLut() {
    QReadLocker locker(pLock);

    return compositeLut;
}

void LutTrain::applyLut(TrainLut &tl, Pixel &pixel) {
    QReadLocker locker(pLock);

    carriage[tl.carriage].luts[tl.position].apply(pixel);
}

void LutTrain::applySum(int carriageNo, Pixel &pixel) {
    QReadLocker locker(pLock);

    carriage[carriageNo].sum.apply(pixel);
}

TableElement LutTrain::getSumTableElement(int carriageNo, int r, int g, int b) {
    QReadLocker locker(pLock);

    return carriage[carriageNo].sum.get(r, g, b);
}


void LutTrain::save(const QString filename) {
    QReadLocker locker(pLock);

    ofstream trainFile(filename.toStdString().c_str(), ios_base::out);

    if (!trainFile.is_open()) {
        throw("Can not write to file");
        return;
    }

    trainFile << "lutTrainFile_v2\n";

    trainFile << "carriage " << carriage.size() << "\n";
    for (int ix=0; ix<carriage.size(); ix++)
        trainFile << "carriage " << ix << " " << carriage[ix].luts.size() << "\n";

    trainFile  << "locked\n";
    for (int ic=0; ic<carriage.size(); ic++) {
        trainFile << "\t";

        for (int il=0; il<carriage[ic].luts.size(); il++)
            trainFile << carriage[ic].luts[il].locked << " ";

        trainFile << "\n";
    }
    trainFile  << "\n";

    trainFile  << "enabled\n";
    for (int ic=0; ic<carriage.size(); ic++) {
        trainFile << "\t";

        for (int il=0; il<carriage[ic].luts.size(); il++)
            trainFile << carriage[ic].luts[il].enabled << " ";

        trainFile << "\n";
    }
    trainFile  << "\n";

    trainFile << "description\n";
    for (int ic=0; ic<carriage.size(); ic++)
        for (int il=0; il<carriage[ic].luts.size(); il++)
            if (!carriage[ic].luts[il].description.empty())
                trainFile << ic << " " << il << " " << carriage[ic].luts[il].description << "\n";

    string blockname;
    for (int ic=0; ic<carriage.size(); ic++)
        for (int il=0; il<carriage[ic].luts.size(); il++) {
            ostringstream number;
            number << "carriage " << ic << " lut " << il;
            blockname = number.str();
            carriage[ic].luts[il].saveCubeFile(trainFile, blockname, false, false);
        }

    trainFile.close();
}

void LutTrain::load(const QString filename) {
    QWriteLocker locker(pLock);

    ifstream inFile;
    inFile.open(filename.toStdString().c_str());

    if (!inFile.is_open()) {
        throw("Could not open file");
    }

    string word;
    int carriageCount = -1;

    inFile >> word;
    if (word != "lutTrainFile_v2")
        throw "expected keyword lutTrainFile_v2";

    inFile >> word >> carriageCount;
    if (word != "carriage")
        throw "expected keyword carriage";
    if (carriageCount == -1)
        throw "could not read carriages in train";

    carriage.resize(carriageCount);
    int carriageNumber, lutCount;
    for (int ic=0; ic<carriage.size(); ic++) {
        lutCount = -1;
        inFile >> word >> carriageNumber >> lutCount;
        if (word != "carriage")
            throw "expecting word carriage";
        if (carriageNumber >= carriageCount)
            throw "given a carriage number too high";
        if (lutCount == -1)
            throw "could not get amount of luts for a carriage";

        carriage[carriageNumber].luts.resize(lutCount);
    }


    int inInt;

    inFile >> word;
    if (word != "locked")
        throw "expecting keyword locked";

    for (int ic=0; ic<carriage.size(); ic++)
        for (int il=0; il<carriage[ic].luts.size(); il++) {

            if (!(inFile >> inInt))
                throw "could not read locked status";
            carriage[ic].luts[il].locked = inInt & 1;
        }


    inFile >> word;
    if (word != "enabled")
        throw "expecting keyword enabled";

    for (int ic=0; ic<carriage.size(); ic++)
        for (int il=0; il<carriage[ic].luts.size(); il++) {

            if (!(inFile >> inInt))
                throw "could not read enabled status";
            carriage[ic].luts[il].enabled = inInt & 1;
        }



    inFile >> word;
    if (word != "description")
        throw "expecting keyword description";

    int carriageIndex, lutIndex;

    do {
        if (!(inFile >> carriageIndex))
            break;
        if (!(inFile >> lutIndex))
            break;

        std::getline(inFile, carriage[carriageIndex].luts[lutIndex].description);
        qDebug() << QString::fromStdString(carriage[carriageIndex].luts[lutIndex].description);
    } while (true);

    inFile.clear(); // clear the error flags of inFile. Since we used an error above to signify the end of the description section

    for (int ic=0; ic<carriage.size(); ic++)
        for (int il=0; il<carriage[ic].luts.size(); il++)
            carriage[ic].luts[il].loadCube(inFile);


    inFile.close();
}

bool LutTrain::getLocked(TrainLut &tl) {
    QReadLocker locker(pLock);

    return carriage[tl.carriage].luts[tl.position].locked;
}

bool LutTrain::getEnabled(TrainLut &tl) {
    QReadLocker locker(pLock);

    return carriage[tl.carriage].luts[tl.position].enabled;
}

void LutTrain::setLocked(TrainLut &tl, bool lockSetting) {
    QWriteLocker locker(pLock);

    carriage[tl.carriage].luts[tl.position].locked = lockSetting;
}

void LutTrain::setEnabled(TrainLut &tl, bool enabledSetting) {
    QWriteLocker locker(pLock);

    carriage[tl.carriage].luts[tl.position].enabled = enabledSetting;
}

QString LutTrain::getDescription(TrainLut &tl) {
    QReadLocker locker(pLock);

    return QString::fromStdString(carriage[tl.carriage].luts[tl.position].description);
}

void LutTrain::setDescription(TrainLut &tl, QString &desc) {
    QWriteLocker locker(pLock);

    carriage[tl.carriage].luts[tl.position].description = desc.toStdString();
}

/*
 * The lutSoFar is just created. It doesn't have the correct values in. Have to do a lutChanged (in LutTrain)
 * to put the correct values into lutSoFar
 */
void LutTrain::addLut(TrainLut &tl, int size) {
    QWriteLocker locker(pLock);

    Lut newLut(size, 1.0);
    newLut.identity();

    if ((tl.position+1) == carriage[tl.carriage].luts.size())
        carriage[tl.carriage].luts.append(newLut);
    else
        carriage[tl.carriage].luts.insert(tl.position+1, newLut);
}

void LutTrain::removeLut(TrainLut &tl) {
    QWriteLocker locker(pLock);

    carriage[tl.carriage].luts.removeAt(tl.position);
}

void LutTrain::addCarriage(int position) {
    QWriteLocker locker(pLock);

    LutCarriage newCarriage;
    if (++position == carriage.size())
        carriage.append(newCarriage);
    else
        carriage.insert(position, newCarriage);
}

void LutTrain::removeCarriage(int position) {
    QWriteLocker locker(pLock);

    carriage.removeAt(position);
}


void LutTrain::setLutZero(TrainLut &tl) {
    QWriteLocker locker(pLock);

    carriage[tl.carriage].luts[tl.position].setZero();
}

void LutTrain::swapCarriageWithNext(int carriagePos) {
    if ((carriagePos < 0) || (carriagePos > (carriage.size()-2)))
        throw "swapCarriageWithNext given carriage index out of bounds";

    QWriteLocker locker(pLock);

    LutCarriage swapper = carriage[carriagePos];
    carriage[carriagePos] = carriage[carriagePos+1];
    carriage[carriagePos+1] = swapper;
}

void LutTrain::swapLutWithNext(int carriagePos, int lutPos) {
    if ((carriagePos < 0) || (carriagePos > (carriage.size()-1)))
        throw "swapLutWithNext given carriage index out of bounds";

    if ((lutPos < 0) || (lutPos > (carriage[carriagePos].luts.size()-2)))
        throw "swapLutWithNext given lut index out of bounds";

    QWriteLocker locker(pLock);

    Lut swapper = carriage[carriagePos].luts[lutPos];
    carriage[carriagePos].luts[lutPos] = carriage[carriagePos].luts[lutPos+1];
    carriage[carriagePos].luts[lutPos+1] = swapper;
}
