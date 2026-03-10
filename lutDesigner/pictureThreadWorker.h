#ifndef PICTURETHREADWORKER_H
#define PICTURETHREADWORKER_H

#include <QThread>
#include <QTimer>
#include <QPixmap>
#include "lutTrain.h"
#include <QLabel>


class PictureThreadWorker : public QObject
{
    Q_OBJECT

    friend class PictureView;

private:
    int loadFileAndScale(QString filename, Raster &scaledPixmap);
    QList<Raster> originalList;
    QList<QImage> processedPictureList;
    QList<QString> pictureFilenames;
    void turnRasterIntoQImage(QImage &image, Raster &raster);
    int currentPicture;
    int width;
    int height;

	QImage graphImage;
	int graphWidth;
	int graphHeight;
    void drawGraph();
    void updateSelection(TrainCoordinate &);
    void showSelection();
    void showSelectionGradual();

    QImage waveformImage;
    int waveformWidth;
    int waveformHeight;
    void drawWaveform();

	QImage noLutImage;

public:
    explicit PictureThreadWorker(QObject *parent = 0);

    const static int ERROR = -1;
    const static int OK = 0;

    int currentJob;
    const static int IDLE = 0;
    const static int APPLYING_FILTER = 1;
    const static int LOADING_IMAGES = 2;
    const static int UPDATING_LUTS = 3;

    bool leaveWhenYouCan;

    bool showPreLut;
    Lut preLut;
    bool showPostLut;
    Lut postLut;


signals:
    void loadFinishedSignal(int result);
    void showResultSignal(QImage *image);
	void graphPictureReadySignal(QImage *);
    void selectionsChangedSignal();
    void lutTrainChangedSignal();
    void waveformPictureReadySignal(QImage *);

public slots:
    void load(const QString &filename);
    void close(int picNumber);
    void show(int picNumber);
    void reloadImages();
    void applyLutTrain();
    void applyLut(Lut &lut, bool usePostLut=true);
    void applyLut(LutTrain &lutTrain);
	void noLut();
    void getSize(const QSize *);
    void handleColourPressed(TrainCoordinate);
    void handleChangedSelections();
    void handleLutTrainChangedViaSelection();
    void handleLutTrainLutChanged(QVector<int> carriageList);
    void handleNewGraphSize(int, int);
    void handleNewWaveformSize(int, int);

    void handlePrevImage();
    void handleNextImage();
    void handleCloseImage();

};

#endif // PICTURETHREADWORKER_H
