#ifndef FILTER_H
#define FILTER_H

#include "Image.h"

class Filter {
public:
    static void applyGreyscale(Image &img);
    static void applyThreshold(Image &img, int threshold);
    static unsigned char computeLuminance(unsigned char r, unsigned char g, unsigned char b);
    static void applyBrightness(Image& img, int brightnessOffset);
    static void applySaltPepperNoise(Image &img, float percentage);

};

#endif