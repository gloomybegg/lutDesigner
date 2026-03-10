#ifndef PICTUREVIEW_H
#define PICTUREVIEW_H

#include <QGraphicsView>
#include "Lut.h"
#include <QThread>
#include <pictureThreadWorker.h>
#include <lutRepScene.h>

class PictureView : public QGraphicsView
{
    Q_OBJECT

private:
    QGraphicsScene scene;
    QPixmap onScreenPixmap;
    QImage onScreenImage;
    QSize currentSize;
    QThread workerThread;
    QLabel *pShowLutColourBlockLabel;
    QLabel *pPercentagesLabel;
    Pixel pushModeAverage;
    QTimer onlyUseLatest;
    QTimer waitForResizesToSettleDown;

public:
    explicit PictureView(QWidget *parent = 0);
    ~PictureView();

    PictureThreadWorker *worker;

    void load(const QString &filename);

    double redInk, greenInk, blueInk;

    int drawMode;
    const static int SATURATION_MODE = 1;
    const static int SHOVE_MODE = 2;
    const static int BRIGHTNESS_MODE = 3;
    const static int PUSHMIDDLE_MODE = 4;
    const static int COLOUR_MODE = 5;

    int strokeStart;

	void show(int);
    int pictureCount();

    void resizeEvent(QResizeEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);

    void setUIsToShowLutColour(QLabel *block, QLabel *percentages);

signals:
    void loadFileSignal(const QString &filename);
    void setSizeSignal(const QSize *);
    void showSignal(int pictureNumber);
    void forceReloadSignal();
    void applyLutTrainSignal();
    void lutChangedViaSelectionSignal();
    void updateDrawDataDisplaySignal(QString);
    void redWarningSignal(bool);
    void greenWarningSignal(bool);
    void blueWarningSignal(bool);
    void noLutSignal();
    void colourOnPicturePressedSignal(int, int, int);
    void colourOnPicturePressedToColourInkSignal(double, double, double);

public slots:
    void loadFileResult(int result);
    void showResult(QImage *image);
    void stopApplyingLuts();
    void handleOrgButtonPressed();
    void handleOrgButtonReleased();
    void updateLutPreviewLabel(TrainCoordinate &);
    void updateLutAndApply();
    void resizeHasSettledDown();
};

#endif // PICTUREVIEW_H
