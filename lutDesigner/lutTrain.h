#ifndef LUTTRAIN_H
#define LUTTRAIN_H

#include "Lut.h"
#include <QImage>
#include "QReadWriteLock"
#include "QWriteLocker"
#include "QReadLocker"
#include "traincoordinate.h"

////////////////////////////////////////////////////////////
/// \brief The LutCarriage class
///
class LutCarriage
{
public:
    QVector<Lut> luts;
    Lut sum;

    LutCarriage();
    void initialiseCarriage();
};

////////////////////////////////////////////////////////////
/// \brief The LutTrain class
///
class LutTrain
{
private:
    /* Data */
    QVector<LutCarriage> carriage;
    Lut compositeLut;

    /* Functions */
    QReadWriteLock *pLock = NULL;

public:
    void initialiseTrain();

    static const int maxLutSize = 64;
    static const int compositeLutSize = 64;

    bool leaveWhenYouCan;
    bool sumAndCompNotFinished;

    LutTrain();
    ~LutTrain();
    LutTrain(const LutTrain &);
    LutTrain &operator==(const LutTrain &);

    static void QImageToRaster(const QImage &from, Raster &to);
    static void RasterToQImage(const Raster &from, QImage &to);
    TableElement getTableElement(TrainCoordinate &te);
    void setTableElement(const TrainCoordinate &tc, const TableElement &te);
    void addLut(TrainLut &tl, int size);
    void removeLut(TrainLut &tl);
    void addCarriage(int position);
    void removeCarriage(int position);
    int lutSize(int carriage, int lut);
    int lutSize(TrainLut &tl);
    int lutMax(TrainLut &tl);
    int carriageSize(int carriagePosition);
    int carriagesCount();
    Lut getCompositeLut();
    void lutChanged(QVector<int> &changedCarriageList);

    void setLutZero(TrainLut &tl);

    bool getLocked(TrainLut &tl);
    bool getEnabled(TrainLut &tl);
    void setLocked(TrainLut &tl, bool lockSetting);
    void setEnabled(TrainLut &tl, bool enabledSetting);
    QString getDescription(TrainLut &tl);
    void setDescription(TrainLut &tl, QString &desc);

    void applyLut(TrainLut &tl, Pixel &pixel);
    void applySum(int carriageNo, Pixel &pixel);

    TableElement getSumTableElement(int carriageNo, int r, int g, int b);

    void swapCarriageWithNext(int carriage);
    void swapLutWithNext(int carriagePos, int lutPos);

    void load(const QString filename);
    void save(const QString filename);
};

#endif // LUTTRAIN_H
