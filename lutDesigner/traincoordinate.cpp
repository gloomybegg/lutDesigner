#include "traincoordinate.h"

TrainLut::TrainLut() {
}

TrainLut::TrainLut(int c, int l) {
    carriage = c;
    position = l;
}

TrainCoordinate::TrainCoordinate() {
}

bool TrainCoordinate::operator==(const TrainCoordinate &right) {
    return (this->red == right.red) && (this->green == right.green) && (this->blue == right.blue) && (this->position == right.position) && (this->carriage == right.carriage);
}
