#ifndef LUTREPSCENE_H
#define LUTREPSCENE_H

#include <QGraphicsScene>
#include <QLabel>
#include <QGraphicsSceneMouseEvent>
#include "lutTrain.h"
#include "pictureThreadWorker.h"
#include "traincoordinate.h"
#include <QCheckBox>
#include <QSpinBox>
#include <QSlider>

class LutRepScene : public QGraphicsScene
{
    Q_OBJECT

private:
    QLabel *pLabel;
    bool colourPreviewShown;


public:
    static const int maxDrawableLut = 10;

    explicit LutRepScene(QObject *parent = 0);

    void draw();

    void setLabelToColour(QLabel *label);
    void mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent);
    bool eventFilter(QObject *watched, QEvent *event);
    int depth;
    int lutPosition;
    int carriagePosition;
    QSpinBox *pLutPositionSpinBox;
    QSpinBox *pCarriagePositionSpinBox;
    QSlider *pDepthSlider;
    void checkLutAndDepthValidValues();
    bool isValid(TrainCoordinate &tc);
    static double getSaturation(Pixel rgbColour);

    static bool nearlyZero(double number);
    static bool nearlyTheSame(double a, double b);

    QCheckBox *pEnabledCheckbox = NULL;
    QCheckBox *pLockedCheckbox = NULL;

    int currentLutPosition();


signals:
    void colourPressedSignal(TrainCoordinate);
    void newSelectionSignal();
    void stopApplyLutsSignal();
    void showCurrentProcessedSignal();
    void lutChangedViaSelectionSignal();
    void lutChangedSignal(QVector<int>);
    void updateLutPreviewLabel(TrainCoordinate &);
    void setDescriptionTextSignal(QString);
    void setDescriptionEnabledSignal(bool);
    void emitChangedSelections();
//    void dontPaintOnLutControlChangesSignal(); // when we check the lut controls are valid. Don't draw them as it can cause the gui to crash
//    void doPaintOnLutControlChangesSignal();

public slots:
    void handleLutTrainChanged();
    void handleSelectionChanged();
    void handleEqualValueRelease();
    void handleEqualSatRelease();
    void handleAllRelease();
    void handleColourOnPreviewPressed(int, int, int);
    void handleResetButton();
    void handleLutEnabled(bool);
    void handleLutLock(bool);
    void handleDescriptionChanged(QString);
    void handleAddLutButton();
    void handleRmLutButton();
    void handleAddCarriageButton();
    void handleRmCarriageButton();
    void handleLutChangedUpdateAll();
    void handleCheckeredSelection(int);
};

#endif // LUTREPSCENE_H
