#ifndef SELECTIONLIST_H
#define SELECTIONLIST_H

#include <QList>
#include "TemplateRaster.h"
#include "traincoordinate.h"
#include "QReadWriteLock"

class SelectionList
{
private:
    QList<TrainCoordinate> selectionList;
    QReadWriteLock lock;

public:
    SelectionList();
    int getSize();
    TrainCoordinate getSelection(int);
    void setSelection(int, const TrainCoordinate &);
	void setSelection(const QList<TrainCoordinate> &);
    void appendSelection(const TrainCoordinate &);
    bool alreadySelected(TrainCoordinate &fineMe);
    int indexOf(TrainCoordinate &findMe);
    static bool alreadySelected(TrainCoordinate &findMe, const QList<TrainCoordinate> &list);
    void getCopy(QList<TrainCoordinate> *);
    void removeSelectionAt(int);
    void clear();
};

#endif // SELECTIONLIST_H
