#include "Filter.h"
#include <iostream>
#include <cmath>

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

void Filter::applyEdgeDetection(Image &img, std::string type){
    std::cout << "Applying edge detection filter: " << type << std::endl;
    // if type == "Sobel":
    //     // Sobel edge detection
    //     Gx = [[-1, 0, 1], [-2, 0, 2], [-1, 0, 1]];
    //     Gy = [[-1, -2, -1], [0, 0, 0], [1, 2, 1]];
    // else if type == "Prewitt":
    //     // Prewitt edge detection
    //     Gx = [[-1, 0, 1], [-1, 0, 1], [-1, 0, 1]];
    //     Gy = [[-1, -1, -1], [0, 0, 0], [1, 1, 1]];
    // else if type == "Scharr":
    //     // Scharr edge detection
    //     Gx = [[-3, 0, 3], [-10, 0, 10], [-3, 0, 3]];
    //     Gy = [[-3, -10, -3], [0, 0, 0], [3, 10, 3]];
    // else if type == "RobertsCross":
    //     // Roberts edge detection
    //     Gx = [[1, 0], [0, -1]];
    //     Gy = [[0, 1], [-1, 0]];
    // else:
    //     std::cerr << "Error: Invalid edge detection type.\n";
    //     return;
    
    // unsigned char *data = img.getData();
    // int width = img.getWidth();
    // int height = img.getHeight();
    // int channels = img.getChannels();

    // Filter::applyGreyscale(img);

    // // create an empty image to store the edge detection result
    // unsigned char *edgeData = new unsigned char[width * height];
    int kernelSize = 3;  // default for 3x3 kernels
    int offset = 1;      // center index for 3x3 kernels
    int Gx[3][3] = {0};
    int Gy[3][3] = {0};

    if (type == "Sobel") {
        int tempGx[3][3] = {
            { -1,  0,  1 },
            { -2,  0,  2 },
            { -1,  0,  1 }
        };
        int tempGy[3][3] = {
            { -1, -2, -1 },
            {  0,  0,  0 },
            {  1,  2,  1 }
        };
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                Gx[i][j] = tempGx[i][j];
                Gy[i][j] = tempGy[i][j];
            }
    }
    else if (type == "Prewitt") {
        int tempGx[3][3] = {
            { -1,  0,  1 },
            { -1,  0,  1 },
            { -1,  0,  1 }
        };
        int tempGy[3][3] = {
            { -1, -1, -1 },
            {  0,  0,  0 },
            {  1,  1,  1 }
        };
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                Gx[i][j] = tempGx[i][j];
                Gy[i][j] = tempGy[i][j];
            }
    }
    else if (type == "Scharr") {
        int tempGx[3][3] = {
            { -3,   0,  3 },
            { -10,  0, 10 },
            { -3,   0,  3 }
        };
        int tempGy[3][3] = {
            { -3, -10, -3 },
            {  0,   0,  0 },
            {  3,  10,  3 }
        };
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                Gx[i][j] = tempGx[i][j];
                Gy[i][j] = tempGy[i][j];
            }
    }
    else if (type == "RobertsCross") {
        kernelSize = 2;  // Roberts uses a 2x2 kernel
        offset = 0;
        int tempGx[2][2] = {
            { 1,  0 },
            { 0, -1 }
        };
        int tempGy[2][2] = {
            { 0,  1 },
            { -1, 0 }
        };
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j) {
                Gx[i][j] = tempGx[i][j];
                Gy[i][j] = tempGy[i][j];
            }
    }
    else {
        std::cerr << "Error: Invalid edge detection type.\n";
        return;
    }

    // Convert image to grayscale first.
    Filter::applyGreyscale(img);

    unsigned char *data = img.getData();
    int width = img.getWidth();
    int height = img.getHeight();
    int channels = img.getChannels(); // Although the image is grayscale, channels may still be > 1.
    
    // Allocate output array (single channel).
    unsigned char *edgeData = new unsigned char[width * height];
    //unsigned char *edgeData = (unsigned char *)malloc(width * height * sizeof(unsigned char));
    // Unrolled convolution for efficiency.
    if (kernelSize == 3) {
        // For each pixel (row i, col j)
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                int sumX = 0, sumY = 0;
                // Top-left
                if (i > 0 && j > 0) {
                    int v = data[((i - 1) * width + (j - 1)) * channels];
                    sumX += v * Gx[0][0];
                    sumY += v * Gy[0][0];
                }
                // Top-center
                if (i > 0) {
                    int v = data[((i - 1) * width + j) * channels];
                    sumX += v * Gx[0][1];
                    sumY += v * Gy[0][1];
                }
                // Top-right
                if (i > 0 && j < width - 1) {
                    int v = data[((i - 1) * width + (j + 1)) * channels];
                    sumX += v * Gx[0][2];
                    sumY += v * Gy[0][2];
                }
                // Middle-left
                if (j > 0) {
                    int v = data[(i * width + (j - 1)) * channels];
                    sumX += v * Gx[1][0];
                    sumY += v * Gy[1][0];
                }
                // Center
                {
                    int v = data[(i * width + j) * channels];
                    sumX += v * Gx[1][1];
                    sumY += v * Gy[1][1];
                }
                // Middle-right
                if (j < width - 1) {
                    int v = data[(i * width + (j + 1)) * channels];
                    sumX += v * Gx[1][2];
                    sumY += v * Gy[1][2];
                }
                // Bottom-left
                if (i < height - 1 && j > 0) {
                    int v = data[((i + 1) * width + (j - 1)) * channels];
                    sumX += v * Gx[2][0];
                    sumY += v * Gy[2][0];
                }
                // Bottom-center
                if (i < height - 1) {
                    int v = data[((i + 1) * width + j) * channels];
                    sumX += v * Gx[2][1];
                    sumY += v * Gy[2][1];
                }
                // Bottom-right
                if (i < height - 1 && j < width - 1) {
                    int v = data[((i + 1) * width + (j + 1)) * channels];
                    sumX += v * Gx[2][2];
                    sumY += v * Gy[2][2];
                }
                // Compute the 2-norm (Euclidean magnitude) of the gradient.
                int magnitude = static_cast<int>(std::sqrt(sumX * sumX + sumY * sumY));
                if (magnitude > 255)
                    magnitude = 255;
                edgeData[i * width + j] = static_cast<unsigned char>(magnitude);
            }
        }
    } 
    else if (kernelSize == 2) {
        // Unrolled convolution for Roberts Cross (2x2 kernel).
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                int sumX = 0, sumY = 0;
                // Top-left (always valid)
                {
                    int v = data[(i * width + j) * channels];
                    sumX += v * Gx[0][0];
                    sumY += v * Gy[0][0];
                }
                // Top-right
                if (j < width - 1) {
                    int v = data[(i * width + (j + 1)) * channels];
                    sumX += v * Gx[0][1];
                    sumY += v * Gy[0][1];
                }
                // Bottom-left
                if (i < height - 1) {
                    int v = data[((i + 1) * width + j) * channels];
                    sumX += v * Gx[1][0];
                    sumY += v * Gy[1][0];
                }
                // Bottom-right
                if (i < height - 1 && j < width - 1) {
                    int v = data[((i + 1) * width + (j + 1)) * channels];
                    sumX += v * Gx[1][1];
                    sumY += v * Gy[1][1];
                }
                int magnitude = static_cast<int>(std::sqrt(sumX * sumX + sumY * sumY));
                if (magnitude > 255)
                    magnitude = 255;
                edgeData[i * width + j] = static_cast<unsigned char>(magnitude);
            }
        }
    }
    img.setChannels(1);
    img.setData(edgeData);
    

    
}