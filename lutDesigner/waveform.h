#ifndef WAVEFORM_H
#define WAVEFORM_H

#include <QObject>
#include <QGraphicsScene>
#include <QImage>

class Waveform : public QGraphicsScene
{
    Q_OBJECT

private:
    QPixmap waveformPixmap;
    QSize currentSize;

public:
    explicit Waveform(QObject *parent = 0);

public slots:
    void handleRequestToDraw(QImage *pImage);
};

#endif // WAVEFORM_H
