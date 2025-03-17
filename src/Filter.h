#ifndef FILTER_H
#define FILTER_H

#include "Image.h"
#include <cmath>
#include <cstring>

class Filter {
public:
    static void applyGreyscale(Image &img);

    static void applyGaussianBlur(Image &img, int kernelSize, float stdev);
};

#endif