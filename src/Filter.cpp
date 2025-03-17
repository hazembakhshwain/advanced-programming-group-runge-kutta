#include "Filter.h"
#include <iostream>
#include <algorithm>  // For std::max and std::min
#include <cstdlib>    // For rand()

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