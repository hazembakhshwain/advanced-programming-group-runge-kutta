#include "Filter.h"
#include <iostream>
#include <algorithm>  // For std::max and std::min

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
void Filter::applyBrightness(Image& img, int brightnessOffset) {
    unsigned char* data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    for (int i = 0; i < width * height * channels; ++i) {
        int new_value = data[i] + brightnessOffset;

        // Pixel value should be in range 0-255
        data[i] = static_cast<unsigned char>(std::max(0, std::min(255, new_value)));
    }
}


// ====== Convolutional FILTER for Image Sharpening ======
void Filter::applySharpening(Image& img) {
    unsigned char* data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    // Copy origin data
    std::vector<unsigned char> newData(data, data + width * height * channels);

    // 3¡Á3 convolution kernel
    const int kernel[3][3] = {
        {  0, -1,  0 },
        { -1,  4, -1 },
        {  0, -1,  0 }
    };

    // For all pixels, except eage pixels
    for (int y = 1; y < height - 1; ++y) {
        // Calculate the start address of each row in advance and use continuous memory to reduce repeated calculations
        unsigned char* prevRow = data + (y - 1) * width * channels;
        unsigned char* currRow = data + y * width * channels;
        unsigned char* nextRow = data + (y + 1) * width * channels;
        unsigned char* newRow = newData.data() + y * width * channels;

        for (int x = 1; x < width - 1; ++x) {
            int pixelIndex = x * channels;
            // For each channel
            for (int c = 0; c < channels; ++c) {
                // Only 3 channels for RGBA
                if (channels == 4 && c == 3) continue;

                int sum = 0;
                // Forward line
                sum += prevRow[(x - 1) * channels + c] * kernel[0][0];
                sum += prevRow[x * channels + c] * kernel[0][1];
                sum += prevRow[(x + 1) * channels + c] * kernel[0][2];
                // Current line
                sum += currRow[(x - 1) * channels + c] * kernel[1][0];
                sum += currRow[x * channels + c] * kernel[1][1];
                sum += currRow[(x + 1) * channels + c] * kernel[1][2];
                // Next line
                sum += nextRow[(x - 1) * channels + c] * kernel[2][0];
                sum += nextRow[x * channels + c] * kernel[2][1];
                sum += nextRow[(x + 1) * channels + c] * kernel[2][2];

                newRow[pixelIndex + c] = static_cast<unsigned char>(std::clamp(sum, 0, 255));
            }
            // RGBA, copy another channel
            if (channels == 4) {
                newRow[pixelIndex + 3] = currRow[pixelIndex + 3];
            }
        }
    }

    // Copy back
    std::copy(newData.begin(), newData.end(), data);
}



