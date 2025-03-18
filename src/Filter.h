#ifndef FILTER_H
#define FILTER_H

#include "Image.h"
#include "Volume.h"
#include <iostream>
#include <cmath>
#include <cstring>

class Filter {
public:
    // Constructor & Destructor
    Filter();
    ~Filter();

    // Greyscale filter
    static void applyGreyscale(Image &img);

    // Threshold filter
    static void applyThreshold(Image &img, int threshold, const std::string& type);
    static unsigned char computeLuminance(unsigned char r, unsigned char g, unsigned char b);

    // Brightness adjustment
    static void applyBrightness(Image& img, int brightnessOffset);
    static void applySharpening(Image& img);

    // Salt & Pepper Noise
    static void applySaltPepperNoise(Image &img, float percentage);

    // Box Blur filter
    static void applyBoxBlur(Image& img, int kernelSize);

    // Median Blur filter
    static void applyMedianBlur(Image &img, int kernelSize);

    // Gaussian Blur filter
    static void applyGaussianBlur(Image &img, int kernelSize, float stdev);

    // Edge detection filter
    static void applyEdgeDetection(Image &img, std::string type);

    // 3D Guassian Blur filter
    static void applyGaussianBlur3D(Volume &vol, int kernelSize, float stdev);

    // 3D Meadian Blur filter
    static void applyMedianBlur3D(Volume &vol, int kernelSize);



private:
    // Helper function to compute the average for box blur
    static unsigned char computeBoxBlurAverage(const Image& img, int x, int y, int kernelSize);
    
};

#endif