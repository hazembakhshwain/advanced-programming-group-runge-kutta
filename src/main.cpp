// src/main.cpp
// A minimal example file showing how to include the stb image headers,
// and how to read and write image files using these headers.
//
// Compilation with (e.g.): cmake --build build
//
// Written by T.M. Davison (2023-25), modified for multiple filters by [Your Group Name]

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <string>

#include "Image.h"
#include "Filter.h"
// #include "Volume.h"
// #include "Projection.h"
// #include "Slice.h"

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] 
                  << " -i <input_image> -o <output_image> [-g] [-t <threshold>] [-b <brightness>] [-n <noise_percentage>] [-x <box_blur_kernel>] [-m <median_blur_kernel>]\n";
        std::cerr << "  -i: Input image file\n";
        std::cerr << "  -o: Output image file\n";
        std::cerr << "  -g: Apply greyscale filter\n";
        std::cerr << "  -t <threshold>: Apply threshold filter (0-255)\n";
        std::cerr << "  -b <brightness>: Adjust brightness (-255 to 255)\n";
        std::cerr << "  -n <noise_percentage>: Add salt & pepper noise (percentage)\n";
        std::cerr << "  -x <box_blur_kernel>: Apply box blur (odd number, e.g., 3, 5, 7)\n";
        std::cerr << "  -m <median_blur_kernel>: Apply median blur (odd number, e.g., 3, 5, 7)\n";
        return 1;
    }

    std::string inputFile, outputFile;
    bool applyGreyscale = false, applyThreshold = false, applyBrightness = false, applySaltPepper = false;
    bool applyBoxBlur = false, applyMedianBlur = false;
    int thresholdValue = -1, brightnessValue = 0, boxBlurKernelSize = 3, medianBlurKernelSize = 3;
    float noisePercentage = 0.0f;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } else if (arg == "-t" || arg == "--threshold") {
            if (i + 1 < argc) {
                thresholdValue = std::stoi(argv[++i]);
                applyThreshold = true;
            }
        } else if (arg == "-b" || arg == "--brightness") {
            if (i + 1 < argc) {
                brightnessValue = std::stoi(argv[++i]);
                applyBrightness = true;
            }
        } else if (arg == "-n" || arg == "--saltpepper") {
            if (i + 1 < argc) {
                noisePercentage = std::stof(argv[++i]) / 100.0f;
                applySaltPepper = true;
            }
        } else if (arg == "-x" || arg == "--boxblur") {
            if (i + 1 < argc) {
                boxBlurKernelSize = std::stoi(argv[++i]);
                if (boxBlurKernelSize % 2 == 0 || boxBlurKernelSize < 1) {
                    std::cerr << "Error: Box blur kernel size must be a positive odd number.\n";
                    return 1;
                }
                applyBoxBlur = true;
            }
        } else if (arg == "-m" || arg == "--medianblur") {
            if (i + 1 < argc) {
                medianBlurKernelSize = std::stoi(argv[++i]);
                if (medianBlurKernelSize % 2 == 0 || medianBlurKernelSize < 1) {
                    std::cerr << "Error: Median blur kernel size must be a positive odd number.\n";
                    return 1;
                }
                applyMedianBlur = true;
            }
        } else {
            outputFile = arg;  // Last argument should be the output file
        }
    }

    if (inputFile.empty() || outputFile.empty()) {
        std::cerr << "Error: Missing input or output file.\n";
        return 1;
    }

    Image img(inputFile);
    if (!img.getData()) {
        return 1;  // Image loading failed
    }

    std::cout << "Image loaded with size " << img.getWidth() << " x " << img.getHeight()
              << " with " << img.getChannels() << " channel(s)." << std::endl;

    // Apply filters
    if (applyGreyscale) {
        Filter::applyGreyscale(img);
        std::cout << "Applied greyscale filter." << std::endl;
    }
    if (applyThreshold) {
        Filter::applyThreshold(img, thresholdValue);
        std::cout << "Applied threshold filter with value " << thresholdValue << "." << std::endl;
    }
    if (applyBrightness) {
        Filter::applyBrightness(img, brightnessValue);
        std::cout << "Applied brightness filter with value " << brightnessValue << "." << std::endl;
    }
    if (applySaltPepper) {
        Filter::applySaltPepperNoise(img, noisePercentage);
        std::cout << "Applied salt & pepper noise with " << (noisePercentage * 100) << "% intensity." << std::endl;
    }
    if (applyBoxBlur) {
        Filter::applyBoxBlur(img, boxBlurKernelSize);
        std::cout << "Applied box blur with kernel size " << boxBlurKernelSize << "." << std::endl;
    }
    if (applyMedianBlur) {
        Filter::applyMedianBlur(img, medianBlurKernelSize);
        std::cout << "Applied median blur with kernel size " << medianBlurKernelSize << "." << std::endl;
    }

    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}