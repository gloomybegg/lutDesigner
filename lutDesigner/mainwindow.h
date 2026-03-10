#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include "lutRepScene.h"
#include "graphs.h"
#include "waveform.h"
#include "selectionlist.h"
#include "persistentstorage.h"
#include "cdldialog.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    bool static shiftPressed;
    bool static controlPressed;
    bool static spacePressed;
    static bool publicSelectionsBusy;
    int savedCubeFileSize;
    bool includePreLutInExport;
    static LutTrain lutTrain;
    static SelectionList selectionList;
    static PersistentStorage storage;
    LutRepScene lutRepScene;
    bool paintOnLutControlChanges;
    static QString openLutTrain;
    static bool lutTrainChanged;

private:
    Ui::MainWindow *ui;
    Graphs graphs;
    Waveform waveform;
    CdlDialog *pCDLdialog;

    bool eventFilter(QObject *, QEvent *event);

    void resizeEvent(QResizeEvent *event);
    void paintEvent(QPaintEvent *event);

    bool firstPaint;

signals:
    void newGraphSizeSignal(int width, int height);
    void newWaveformSizeSignal(int width, int height);
    void setLutPositionSpinBox(int);
    void setCarriagePositionSpinBox(int);
    void applyLutTrainSignal();
    void lutChangedFromPosition(QVector<int> carriages);
    void nextPictureSignal();
    void prevPictureSignal();
    void executeCheckeredSelection(int);

private slots:
    void handleLoadImage();
    void handleExit();
    void handleSaveCube();
    void handleSaveACV();
    void handleNewLutTrain();
    void handleLoadLutTrain();
    void handleSaveLutTrain();
    void handleSaveAsLutTrain();

    void handleCDLdialog();

    void handlePrevLutLayer();
    void handleNextLutLayer();

    void carriageSpinBoxChanged(int newValue);
    void lutSpinBoxChanged(int newValue);
    void handleLutDepthSliderMoved(int newValue);

    void handleInkPressed();
    void setInkColour(double red, double green, double blue);
    void handleShovePressed(bool);
    void handleSaturationPressed(bool);
    void handleBrightnessPressed(bool);
    void handleColourPressed(bool);
    void handlePushMiddlePressed(bool);

    void handleRedWarning(bool);
    void handleGreenWarning(bool);
    void handleBlueWarning(bool);

    void paintLutRepresentation();

    void handleShowPreLut(bool);
    void handleLoadPreLut();
    void handleShowPostLut(bool);
    void handleLoadPostLut();

    void handleIncludePreLutInExport(bool);

    void handleDontPaintOnLutControlChanges();
    void handleDoPaintOnLutControlChanges();

    void handleSwapCarriage();
    void handleSwapLut();
    void handleCheckeredSelection();

    void closeEvent(QCloseEvent *closeEvent);
};

#endif // MAINWINDOW_H
