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

void Filter::applyGaussianBlur(Image &img, int kernelSize, float stdev) {
    unsigned char *data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    if (channels < 3) {
        std::cerr << "Error: Image does not have RGB channels. Gaussian blur not applied.\n";
        return;
    }

    // create a Gaussian kernel of specified size and standard deviation
    float kernel[kernelSize][kernelSize];
    float kernelSum = 0.0f;
    for (int x = 0; x < kernelSize; ++x) {
        for (int y = 0; y < kernelSize; ++y) {
            kernel[x][y] = exp(-0.5 * (pow(x - kernelSize / 2, 2) + pow(y - kernelSize / 2, 2)) / pow(stdev, 2));
            kernelSum += kernel[x][y];
        }
    }
    // normalise the Gaussian kernel
    for (int x = 0; x < kernelSize; ++x) {
        for (int y = 0; y < kernelSize; ++y) {
            kernel[x][y] /= kernelSum;
        }
    }

    // temporary buffer for output (to avoid overwriting the original data)
    unsigned char *tempData = new unsigned char[width * height * channels];
    std::memcpy(tempData, data, width * height * channels);

    // apply the Guassian blur filter with zero-padding
    for (int x = 0; x < height; ++x) {
        for (int y = 0; y < width; ++y) {
            for (int c = 0; c < std::min(channels, 3); ++c) { // each pixel in x,y and each channel
                float sum = 0;
                for (int kx = 0; kx < kernelSize; ++kx) { // each element in the kernel
                    for (int ky = 0; ky < kernelSize; ++ky) {
                        // if the coordinates are outside the image, the pixel is ignored - equivalent to zero-padding
                        int pixelX = x + kx - kernelSize / 2;
                        int pixelY = y + ky - kernelSize / 2;
                        if (pixelX >= 0 && pixelX < height && pixelY >= 0 && pixelY < width) {
                            int pixelIndex = (pixelX * width + pixelY) * channels + c;
                            sum += data[pixelIndex] * kernel[kx][ky];
                        }
                    }
                }
                // weighted sum: combines neighboring pixel values using Gaussian weights to compute the new pixel value
                tempData[(x * width + y) * channels + c] = static_cast<unsigned char>(sum);
            }
        }
    }

    // copy the result back to the original image data
    std::memcpy(data, tempData, width * height * channels);
    delete[] tempData;
}