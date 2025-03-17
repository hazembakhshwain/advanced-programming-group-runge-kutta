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


void Filter::applyBrightness(Image& img, int brightnessOffset) {
    unsigned char* data = img.getData();

    // Get image's width, height, channels
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    for (int i = 0; i < width * height * channels; ++i) {
        int new_value = data[i] + brightnessOffset;

        // Pixel value should in range 0-255
        data[i] = static_cast<unsigned char>(std::max(0, std::min(255, new_value)));
    }
}

