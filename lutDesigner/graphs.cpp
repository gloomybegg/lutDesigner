#include "graphs.h"

Graphs::Graphs(QObject *parent) :
    QGraphicsScene(parent)
{
}

void Graphs::handleRequestToDraw(QImage *pImage) {
	graphPixmap.convertFromImage(*pImage);

	clear();
    addPixmap(graphPixmap);
}

