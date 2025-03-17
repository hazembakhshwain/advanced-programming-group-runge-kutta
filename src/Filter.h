#ifndef FILTER_H
#define FILTER_H

#include "Image.h"

class Filter {
public:
    static void applyGreyscale(Image &img);
    static void applySaltPepperNoise(Image &img, float percentage);
};

#endif