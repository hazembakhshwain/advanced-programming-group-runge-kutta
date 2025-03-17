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

void Filter::applySaltPepperNoise(Image &img, float percentage) {
    unsigned char *data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    if (channels < 1) {
        std::cerr << "Error: Image does not have any channels. Noise filter not applied.\n";
        return;
    }

    // based on the random chance, change the pixel to black or white
    // also consider the channels (if more than 3 channels ignore alpha channel)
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