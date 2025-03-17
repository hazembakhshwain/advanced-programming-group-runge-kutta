#include "Filter.h"
#include <iostream>
#include <algorithm>  // For std::max and std::min
#include <cstdlib>    // For rand()
#include <cstring>    // For memcpy
#include <cmath>      // For math functions

Filter::Filter() {}
Filter::~Filter() {}

// ====== GREYSCALE FILTER ======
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

// ====== THRESHOLD FILTER ======
unsigned char Filter::computeLuminance(unsigned char r, unsigned char g, unsigned char b) {
    return static_cast<unsigned char>(0.2126 * r + 0.7152 * g + 0.0722 * b);
}

void Filter::applyThreshold(Image &img, int threshold) {
    if (threshold < 0 || threshold > 255) {
        std::cerr << "Error: Threshold value must be between 0 and 255.\n";
        return;
    }

    unsigned char *data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    if (channels == 1) {  // Grayscale image
        for (int i = 0; i < width * height; ++i) {
            data[i] = (data[i] < threshold) ? 0 : 255;
        }
    } else if (channels == 3 || channels == 4) {  // RGB(A) image
        for (int i = 0; i < width * height; ++i) {
            int index = i * channels;
            unsigned char r = data[index];
            unsigned char g = data[index + 1];
            unsigned char b = data[index + 2];

            unsigned char intensity = computeLuminance(r, g, b);
            data[index] = data[index + 1] = data[index + 2] = (intensity < threshold) ? 0 : 255;

            // Preserve alpha channel if present
            if (channels == 4) {
                data[index + 3] = data[index + 3];
            }
        }
    }
}

// ====== BRIGHTNESS FILTER ======
void Filter::applyBrightness(Image &img, int brightnessOffset) {
    unsigned char *data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    for (int i = 0; i < width * height * channels; ++i) {
        int new_value = data[i] + brightnessOffset;

        // Pixel value should be in range 0-255
        data[i] = static_cast<unsigned char>(std::max(0, std::min(255, new_value)));
    }
}

// ====== SALT & PEPPER NOISE FILTER ======
void Filter::applySaltPepperNoise(Image &img, float percentage) {
    unsigned char *data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    if (channels < 1) {
        std::cerr << "Error: Image does not have any channels. Noise filter not applied.\n";
        return;
    }

    int totalPixels = width * height;
    int numSaltPepper = static_cast<int>(totalPixels * percentage); // Number of pixels to modify

    for (int i = 0; i < numSaltPepper; i++) {
        int randIndex = rand() % totalPixels; // Random pixel index
        int pixelStart = randIndex * channels; // Convert to index in the data array

        float r = static_cast<float>(rand()) / RAND_MAX;
        unsigned char noiseValue = (r < 0.5) ? 0 : 255; // 50% chance of black or white

        // Apply noise only to RGB channels (0, 1, 2)
        for (int j = 0; j < std::min(channels, 3); j++) {
            data[pixelStart + j] = noiseValue;
        }
    }
}

// ====== BOX BLUR FILTER ======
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

    // Create a temporary copy of the image data to avoid modifying while processing
    unsigned char* tempData = new unsigned char[width * height * channels];
    std::memcpy(tempData, data, width * height * channels);

    int halfKernel = kernelSize / 2;

    // Apply box blur to each channel separately
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int index = (y * width + x) * channels;

            for (int c = 0; c < channels; ++c) {  // Process each color channel separately
                float sum = 0.0f;
                int count = 0;

                // Iterate over the kernel region
                for (int ky = -halfKernel; ky <= halfKernel; ++ky) {
                    for (int kx = -halfKernel; kx <= halfKernel; ++kx) {
                        int newX = x + kx;
                        int newY = y + ky;

                        // Check bounds to avoid accessing outside the image
                        if (newX >= 0 && newX < width && newY >= 0 && newY < height) {
                            int neighborIndex = (newY * width + newX) * channels + c;
                            sum += data[neighborIndex];
                            count++;
                        }
                    }
                }

                // Store the computed blur value in the tempData array
                tempData[index + c] = static_cast<unsigned char>(sum / count);
            }
        }
    }

    // Copy the blurred data back to the original image
    std::memcpy(data, tempData, width * height * channels);
    delete[] tempData;
}