#include "waveform.h"

Waveform::Waveform(QObject *parent) :
    QGraphicsScene(parent) {

}

void Waveform::handleRequestToDraw(QImage *pImage) {
    waveformPixmap.convertFromImage(*pImage);

    clear();
    addPixmap(waveformPixmap);
}

