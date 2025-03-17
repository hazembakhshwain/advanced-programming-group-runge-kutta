// src/Filter.cpp
#include "Filter.h"
#include <cstring> // Include for memcpy
#include <cmath>

Filter::Filter() {}
Filter::~Filter() {}

// Existing grayscale implementation (from Dev branch)
void Filter::applyGreyscale(Image& img) {
    if (img.getChannels() < 3) {
        std::cerr << "Error: Image must have RGB channels for greyscale conversion.\n";
        return;
    }

    for (int i = 0; i < img.getWidth() * img.getHeight(); ++i) {
        int index = i * img.getChannels();
        unsigned char r = img.getData()[index];
        unsigned char g = img.getData()[index + 1];
        unsigned char b = img.getData()[index + 2];

        // Luminance formula: Y = 0.2126R + 0.7152G + 0.0722B
        unsigned char luminance = static_cast<unsigned char>(0.2126f * r + 0.7152f * g + 0.0722f * b);

        img.getData()[index] = luminance;
        img.getData()[index + 1] = luminance;
        img.getData()[index + 2] = luminance;
    }
    img.setChannels(1); // Convert to single-channel grayscale
}

unsigned char Filter::computeBoxBlurAverage(const Image& img, int x, int y, int kernelSize) {
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();
    const unsigned char* data = img.getData(); // Use const pointer since img is const

    int halfKernel = kernelSize / 2;
    float sum = 0.0f;
    int count = 0;

    // Iterate over the kernel region
    for (int ky = -halfKernel; ky <= halfKernel; ++ky) {
        for (int kx = -halfKernel; kx <= halfKernel; ++kx) {
            int newX = x + kx;
            int newY = y + ky;

            // Check bounds to avoid accessing outside the image
            if (newX >= 0 && newX < width && newY >= 0 && newY < height) {
                int index = (newY * width + newX) * channels;
                // Average across all channels (e.g., RGB) or use the first channel for grayscale
                for (int c = 0; c < channels; ++c) {
                    sum += data[index + c];
                }
                count += channels; // Count the number of values added
            }
        }
    }

    // Return the average, clamped to [0, 255]
    return static_cast<unsigned char>(std::min(255.0f, std::max(0.0f, sum / count)));
}

void Filter::applyBoxBlur(Image& img, int kernelSize) {
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        std::cerr << "Error: Kernel size must be a positive odd number.\n";
        return;
    }

    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();
    unsigned char* data = img.getData();

    // Create a copy of the image data to avoid modifying it while blurring
    unsigned char* tempData = new unsigned char[width * height * channels];
    memcpy(tempData, data, width * height * channels); // Use memcpy without std::

    // Apply box blur to each pixel
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int index = (y * width + x) * channels;
            for (int c = 0; c < channels; ++c) {
                // Compute the average for this channel
                tempData[index + c] = computeBoxBlurAverage(img, x, y, kernelSize);
            }
        }
    }

    // Copy the blurred data back to the original image
    memcpy(data, tempData, width * height * channels); // Use memcpy without std::
    delete[] tempData;
}