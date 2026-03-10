#ifndef PIXEL_H
#define PIXEL_H


class Pixel {
public:
    double r;
    double g;
    double b;

    Pixel &set(double newValue);
    Pixel operator+(const Pixel &other);
    Pixel operator*(const double mult);
    Pixel operator/(const double div);
};

#endif // PIXEL_H
