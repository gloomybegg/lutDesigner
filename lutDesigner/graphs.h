#ifndef GRAPHS_H
#define GRAPHS_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include "Lut.h"
#include <QResizeEvent>

class Graphs : public QGraphicsScene
{
    Q_OBJECT

private:
	QPixmap graphPixmap;

public:
    explicit Graphs(QObject *parent = 0);

signals:

public slots:
	void handleRequestToDraw(QImage *pImage);
};

#endif // GRAPHS_H
