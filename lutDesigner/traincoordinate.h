#ifndef TRAINCOORDINATE_H
#define TRAINCOORDINATE_H

#include "Lut.h"

class TrainLut {
public:
    int carriage;
    int position;

    TrainLut();
    TrainLut(int, int);
};

class TrainCoordinate : public TrainLut
{
public:
    int red;
    int green;
    int blue;
    TableElement startValue; // utility member. Keep the orginal values here when modifying LUTs

    TrainCoordinate();
    bool operator==(const TrainCoordinate &);
};

#endif // TRAINCOORDINATE_H
