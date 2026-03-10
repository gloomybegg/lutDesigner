#include "selectionlist.h"
#include "QReadLocker"
#include "QWriteLocker"

SelectionList::SelectionList()
{

}

int SelectionList::getSize() {
    QReadLocker locker(&lock);
    return selectionList.size();
}

TrainCoordinate SelectionList::getSelection(int position) {
    QReadLocker locker(&lock);
	return selectionList[position];
}

void SelectionList::setSelection(int position, const TrainCoordinate &tc) {
	QWriteLocker locker(&lock);
	
	selectionList[position] = tc;
}

void SelectionList::setSelection(const QList<TrainCoordinate> &sl) {
	QWriteLocker locker(&lock);

	selectionList = sl;
}

void SelectionList::appendSelection(const TrainCoordinate &tc) {
	QWriteLocker locker(&lock);
	
	selectionList. append(tc);
}

bool SelectionList::alreadySelected(TrainCoordinate &findMe) {
    QReadLocker locker(&lock);

    for (int ix=0; ix<selectionList.size(); ix++)
        if (findMe == selectionList[ix])
            return true;

    return false;
}

int SelectionList::indexOf(TrainCoordinate &findMe) {
    QReadLocker locker(&lock);

    for (int ix=0; ix<selectionList.size(); ix++)
        if (findMe == selectionList[ix])
            return ix;

    return -1;
}

bool SelectionList::alreadySelected(TrainCoordinate &findMe, const QList<TrainCoordinate> &list) {
    for (int ix=0; ix<list.size(); ix++)
        if (findMe == list[ix])
            return true;

    return false;
}


void SelectionList::getCopy(QList<TrainCoordinate> *copy) {
    QReadLocker locker(&lock);
    *copy = selectionList;
}

void SelectionList::removeSelectionAt(int ix) {
    QWriteLocker locker(&lock);
    selectionList.removeAt(ix);
}

void SelectionList::clear() {
    QWriteLocker locker(&lock);
    selectionList.clear();
}
