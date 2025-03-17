/*
 * @Author: esemsc-tc324 tc324@ic.ac.uk
 * @Date: 2025-03-17 14:53:45
 * @LastEditors: esemsc-tc324 tc324@ic.ac.uk
 * @LastEditTime: 2025-03-17 15:28:28
 * @FilePath: /advanced-programming-group-runge-kutta/src/Filter.cpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "Filter.h"
#include <iostream>

void Filter::applyGreyscale(Image &img) {
    unsigned char *data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    if (channels < 3) {
        std::cerr << "Error: Image does not have RGB channels. Greyscale conversion not needed.\n";
        return;
    }

    for (int i = 0; i < width * height; ++i) {
        int index = i * channels;
        unsigned char r = data[index];
        unsigned char g = data[index + 1];
        unsigned char b = data[index + 2];

        // Compute luminance using the standard greyscale formula
        unsigned char grey = static_cast<unsigned char>(0.2126 * r + 0.7152 * g + 0.0722 * b);

        // Assign the computed greyscale value to R, G, and B channels
        data[index] = grey;
        data[index + 1] = grey;
        data[index + 2] = grey;

        // If the image has an alpha channel, keep it unchanged
        if (channels == 4) {
            data[index + 3] = data[index + 3];  // Preserve alpha
        }
    }
}

void Filter::applyMedianBlur(Image &img, int kernelSize) {
    //this function applies a median filter to the image
    //parameters:
    //  img: the image to be processed
    //  kernelSize: the size of the kernel (must be positive)   
    //returns:
    //  void
    
    // check kernel size
    if (kernelSize < 1) {
        std::cerr << "Error: Kernel size must be positive." << std::endl;
        return;
    }
    // if kernel size is even, adjust to next odd number
    if (kernelSize % 2 == 0) {
        std::cerr << "Warning: Kernel size is even, adjusting to " << kernelSize + 1 << "." << std::endl;
        kernelSize++;
    }
    int half = kernelSize / 2;

    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();
    unsigned char* inputData = img.getData();

    if (!inputData) {
        std::cerr << "Error: No image data available for median blur." << std::endl;
        return;
    }

    // copy the original data
    std::vector<unsigned char> newData(width * height * channels, 0);

    // use a sliding window to apply median filter
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // for each channel
            for (int c = 0; c < channels; ++c) {
                std::vector<unsigned char> neighborhood;

                // collect the pixel values in the neighborhood
                for (int ky = -half; ky <= half; ++ky) {
                    for (int kx = -half; kx <= half; ++kx) {
                        int nx = x + kx;
                        int ny = y + ky;

                        // check if the pixel is within the image boundaries
                        if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                            int idx = (ny * width + nx) * channels + c;
                            neighborhood.push_back(inputData[idx]);
                        }
                    }
                }
                // sort the neighborhood values
                std::sort(neighborhood.begin(), neighborhood.end());
                int medianIndex = neighborhood.size() / 2;
                unsigned char medianValue = neighborhood[medianIndex];

                int index = (y * width + x) * channels + c;
                newData[index] = medianValue;
            }
        }
    }

    // copy the new data back to the image
    for (size_t i = 0; i < newData.size(); ++i) {
        inputData[i] = newData[i];
    }
}