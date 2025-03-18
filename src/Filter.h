#ifndef FILTER_H
#define FILTER_H

#include "Image.h"
#include "Volume.h"
#include <iostream>
#include <algorithm>  // For std::max and std::min
#include <cstdlib>    // For rand()
#include <cstring>    // For memcpy
#include <cmath>      // For math functions
#include <vector>     // For Median Blur


class Filter {
public:
    // Constructor & Destructor
    Filter();
    ~Filter();

    // Greyscale filter
    static void applyGreyscale(Image &img);

    // Threshold filter
    static void applyThreshold(Image &img, int threshold, const std::string& type= "HSV");

    // Brightness adjustment
    static void applyBrightness(Image& img, int brightnessOffset);
    static void applySharpening(Image& img);

    // Salt & Pepper Noise
    static void applySaltPepperNoise(Image &img, float percentage);

    // Histogram Equalization with color space option
    // type: 0 = HSV value channel (default), 1 = HSL luminance channel
    static void applyHistogramEqualization(Image &img, std::string type="HSV");

    // Box Blur filter
    static void applyBoxBlur(Image& img, int kernelSize);
    static void horizontalBoxBlur(unsigned char* input, unsigned char* output, int width, int height, int channels, int kernelSize);
    static void verticalBoxBlur(unsigned char* input, unsigned char* output, int width, int height, int channels, int kernelSize);

    // Median Blur filter
    static void applyMedianBlur(Image &img, int kernelSize);

    // Gaussian Blur filter
    static void applyGaussianBlur(Image &img, int kernelSize, float stdev);

    // Edge detection filter
    static void applyEdgeDetection(Image &img, std::string type);

    // 3D Gaussian Blur filter
    static void applyGaussianBlur3D(Volume &vol, int kernelSize, float stdev);

    // 3D Median Blur filter
    static void applyMedianBlur3D(Volume &vol, int kernelSize);



private:
    // Helper functions for sorting (QuickSort): used by MedianBlur
    static void quickSort(std::vector<unsigned char>& arr, int low, int high);
    static int partition(std::vector<unsigned char>& arr, int low, int high);
    
};

#endif