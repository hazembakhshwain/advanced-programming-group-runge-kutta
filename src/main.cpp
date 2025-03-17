// src/main.cpp
// Handles command-line image processing based on specified filters.
//
// Compilation: cmake --build build
//
// Written by T.M. Davison (2023-25), modified for multiple filters by [Your Group Name]

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <string>
#include <vector>

#include "Image.h"
#include "Filter.h"

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] 
                  << " -i <input_image> <filters> <output_image>\n";
        std::cerr << "  -i <input_image>: Specify input image file\n";
        std::cerr << "  -g, --greyscale: Apply greyscale filter\n";
        std::cerr << "  -b, --brightness <value>: Adjust brightness (-255 to 255)\n";
        std::cerr << "  -h, --histogram <type>: Apply histogram equalization (HSV, HSL)\n";
        std::cerr << "  -r, --blur <type> <size> [<stdev>]: Apply blur (Gaussian 5 2.0, Box 7, Median 3)\n";
        std::cerr << "  -e, --edge <type>: Apply edge detection (Sobel, Prewitt, Scharr, RobertsCross)\n";
        std::cerr << "  -p, --sharpen: Apply Laplacian sharpening\n";
        std::cerr << "  -n, --saltpepper <amount>: Add salt & pepper noise\n";
        std::cerr << "  -t, --threshold <value> <type>: Apply thresholding (e.g., 128 HSV, 64 HSL)\n";
        return 1;
    }

    std::string inputFile, outputFile;
    bool applyGreyscale = false, applyHistogram = false, applySharpen = false;
    bool applyThreshold = false, applyBrightness = false, applySaltPepper = false;
    bool applyBlur = false, applyEdgeDetection = false;
    int brightnessValue = 0, thresholdValue = -1, saltPepperAmount = 0;
    int blurSize = 3, gaussianBlurSize = 3;
    float gaussianBlurStdev = 2.0f;
    std::string histogramType, blurType, edgeType, thresholdType;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } else if (arg == "-b" || arg == "--brightness") {
            if (i + 1 < argc) {
                brightnessValue = std::stoi(argv[++i]);
                applyBrightness = true;
            }
        } else if (arg == "-h" || arg == "--histogram") {
            if (i + 1 < argc) {
                histogramType = argv[++i];
                applyHistogram = true;
            }
        } else if (arg == "-r" || arg == "--blur") {
            if (i + 2 < argc) {
                blurType = argv[++i];
                blurSize = std::stoi(argv[++i]);
                if (blurType == "Gaussian" && i + 1 < argc) {
                    gaussianBlurStdev = std::stof(argv[++i]);
                }
                applyBlur = true;
            }
        } else if (arg == "-e" || arg == "--edge") {
            if (i + 1 < argc) {
                edgeType = argv[++i];
                applyEdgeDetection = true;
            }
        } else if (arg == "-p" || arg == "--sharpen") {
            applySharpen = true;
        } else if (arg == "-n" || arg == "--saltpepper") {
            if (i + 1 < argc) {
                saltPepperAmount = std::stoi(argv[++i]);
                applySaltPepper = true;
            }
        } else if (arg == "-t" || arg == "--threshold") {
            if (i + 2 < argc) {
                thresholdValue = std::stoi(argv[++i]);
                thresholdType = argv[++i];
                applyThreshold = true;
            }
        } else if (arg == "-p" || arg == "--sharpen") {
            applySharpen = true;
        } else {
            outputFile = arg;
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

    std::cout << "Image loaded: " << img.getWidth() << "x" << img.getHeight() 
              << " with " << img.getChannels() << " channels.\n";

    // Apply filters
    if (applyGreyscale) {
        Filter::applyGreyscale(img);
        std::cout << "Applied greyscale filter.\n";
    }
    if (applyBrightness) {
        Filter::applyBrightness(img, brightnessValue);
        std::cout << "Applied brightness filter (" << brightnessValue << ").\n";
    }
    // if (applyHistogram) {
    //     Filter::applyHistogramEqualization(img, histogramType);
    //     std::cout << "Applied histogram equalization (" << histogramType << ").\n";
    // }
    if (applyBlur) {
        if (blurType == "Gaussian") {
            Filter::applyGaussianBlur(img, blurSize, gaussianBlurStdev);
            std::cout << "Applied Gaussian blur (" << blurSize << ", stdev " << gaussianBlurStdev << ").\n";
        } else if (blurType == "Box") {
            Filter::applyBoxBlur(img, blurSize);
            std::cout << "Applied box blur (" << blurSize << ").\n";
        } else if (blurType == "Median") {
            Filter::applyMedianBlur(img, blurSize);
            std::cout << "Applied median blur (" << blurSize << ").\n";
        }
    }
    if (applyEdgeDetection) {
        Filter::applyEdgeDetection(img, edgeType);
        std::cout << "Applied edge detection (" << edgeType << ").\n";
    }
    if (applySharpen) {
        Filter::applySharpening(img);
        std::cout << "Applied Laplacian sharpening.\n";
    }
    if (applySaltPepper) {
        Filter::applySaltPepperNoise(img, saltPepperAmount);
        std::cout << "Applied salt & pepper noise (" << saltPepperAmount << ").\n";
    }
    // if (applyThreshold) {
    //     Filter::applyThreshold(img, thresholdValue, thresholdType);
    //     std::cout << "Applied threshold (" << thresholdValue << ", " << thresholdType << ").\n";
    // }

    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}