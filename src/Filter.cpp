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
//void Filter::applySharpening(Image& img) {
//    unsigned char* data = img.getData();
//    int width = img.getWidth();
//    int height = img.getHeight();
//    int channels = img.getChannels();
//
//    // check channel numbers£¨1, 3, 4£©
//    if (channels != 1 && channels != 3 && channels != 4) {
//        std::cerr << "Error: Unsupported number of channels (" << channels << "). Sharpening not applicable.\n";
//        return;
//    }
//
//    std::vector<unsigned char> newData(width * height * channels);
//
//    // 3¡Á3 Laplacian Kernel
//    const int kernel[3][3] = {
//        {  0, -1,  0 },
//        { -1,  4, -1 },
//        {  0, -1,  0 }
//    };
//
//    int paddedWidth = width + 2;
//    int paddedHeight = height + 2;
//    std::vector<unsigned char> paddedData(paddedWidth * paddedHeight * channels);
//
//    for (int y = 0; y < paddedHeight; ++y) {
//        for (int x = 0; x < paddedWidth; ++x) {
//            int srcY = std::max(0, std::min(height - 1, y - 1));
//            int srcX = std::max(0, std::min(width - 1, x - 1));
//            int srcIndex = (srcY * width + srcX) * channels;
//            int padIndex = (y * paddedWidth + x) * channels;
//
//            for (int c = 0; c < channels; ++c) {
//                paddedData[padIndex + c] = data[srcIndex + c];
//            }
//        }
//    }
//
//    // Laplacian£¬add back to original image
//    for (int y = 1; y < paddedHeight - 1; ++y) {
//        for (int x = 1; x < paddedWidth - 1; ++x) {
//            for (int c = 0; c < channels; ++c) {
//                // RGBA, Alpha keeps same
//                if (channels == 4 && c == 3) {
//                    int originalAlpha = paddedData[((y)*paddedWidth + (x)) * channels + 3];
//                    newData[((y - 1) * width + (x - 1)) * channels + 3] = originalAlpha;
//                    continue;
//                }
//
//                int sum = 0;
//
//                sum += paddedData[((y - 1) * paddedWidth + (x - 1)) * channels + c] * kernel[0][0];
//                sum += paddedData[((y - 1) * paddedWidth + (x)) * channels + c] * kernel[0][1];
//                sum += paddedData[((y - 1) * paddedWidth + (x + 1)) * channels + c] * kernel[0][2];
//
//                sum += paddedData[((y)*paddedWidth + (x - 1)) * channels + c] * kernel[1][0];
//                sum += paddedData[((y)*paddedWidth + (x)) * channels + c] * kernel[1][1];
//                sum += paddedData[((y)*paddedWidth + (x + 1)) * channels + c] * kernel[1][2];
//
//                sum += paddedData[((y + 1) * paddedWidth + (x - 1)) * channels + c] * kernel[2][0];
//                sum += paddedData[((y + 1) * paddedWidth + (x)) * channels + c] * kernel[2][1];
//                sum += paddedData[((y + 1) * paddedWidth + (x + 1)) * channels + c] * kernel[2][2];
//
//                // I_sharp = I_original + G
//                int originalValue = paddedData[((y)*paddedWidth + (x)) * channels + c];
//                int sharpValue = originalValue + sum;
//
//                // in range 0-255
//                newData[((y - 1) * width + (x - 1)) * channels + c] = static_cast<unsigned char>(std::clamp(sharpValue, 0, 255));
//            }
//        }
//    }
//    // Update image
//    std::copy(newData.begin(), newData.end(), data);
//}


void Filter::applySharpening(Image& img) {
    // Get image information
    unsigned char* data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels();

    // Check the channel£¨1, 3, 4£©
    if (channels != 1 && channels != 3 && channels != 4) {
        std::cerr << "Error: Unsupported number of channels (" << channels << "). Sharpening not applicable.\n";
        return;
    }

    std::vector<unsigned char> newData(width * height * channels);

    // 3¡Á3 Laplacian Kernel
    const int kernel[9] = {
         0, -1,  0,
        -1,  4, -1,
         0, -1,  0
    };

    // Precompute convolution offset indices to avoid inner loops
    const int offset[9] = {
        -width - 1, -width, -width + 1,
        -1,         0,        1,
         width - 1,  width,  width + 1
    };

    // Iterate over all pixels
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int centerIdx = (y * width + x) * channels;

            for (int c = 0; c < channels; ++c) {
                // Keep Alpha channel
                if (channels == 4 && c == 3) {
                    newData[centerIdx + c] = data[centerIdx + c];
                    continue;
                }

                int sum = 0;

                // Apply the 3x3 convolution kernel using precomputed offset indices
                for (int i = 0; i < 9; ++i) {
                    int neighborX = x + (i % 3 - 1);
                    int neighborY = y + (i / 3 - 1);

                    // Boundary check to prevent accessing out-of-bounds pixels
                    if (neighborX >= 0 && neighborX < width && neighborY >= 0 && neighborY < height) {
                        int neighborIdx = centerIdx + offset[i] * channels + c;
                        sum += data[neighborIdx] * kernel[i];
                    }
                }

                // I_sharp = I_original + G
                int sharpValue = data[centerIdx + c] + sum;

                // Range in 0-255
                newData[centerIdx + c] = static_cast<unsigned char>(std::max(0, std::min(255, sharpValue)));
            }
        }
    }

    // Update the original image data
    std::copy(newData.begin(), newData.end(), data);
}



