// src/Filter.h
#ifndef FILTER_H
#define FILTER_H

#include "Image.h"
#include <iostream>

class Filter {
public:
    Filter();
    ~Filter();

    // Method to apply greyscale filter
    static void applyGreyscale(Image& img);

    // Method for box blur
    static void applyBoxBlur(Image& img, int kernelSize);

private:
    // Helper function to compute the average of a kernel region
    static unsigned char computeBoxBlurAverage(const Image& img, int x, int y, int kernelSize);
};

#endif