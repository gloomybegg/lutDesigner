#include "pixel.h"

Pixel &Pixel::set(const double newValue) {
    r = newValue;
    g = newValue;
    b = newValue;

    return *this;
}

Pixel Pixel::operator+(const Pixel &other) {
    Pixel tmp;

    tmp.r = r + other.r;
    tmp.g = g + other.g;
    tmp.b = b + other.b;

    return tmp;
}

Pixel Pixel::operator*(const double mult) {
    Pixel tmp;

    tmp.r = r * mult;
    tmp.g = g * mult;
    tmp.b = b * mult;

    return tmp;
}

Pixel Pixel::operator/(const double div) {
    Pixel tmp;

    tmp.r = r / div;
    tmp.g = g / div;
    tmp.b = b / div;

    return tmp;
}


