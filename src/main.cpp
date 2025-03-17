#include <iostream>
#include <string>
#include "Image.h"
#include "Filter.h"

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " -i <input_image> [-g] [-t <threshold>] [-b <brightness>] <output_image>\n";
        return 1;
    }

    std::string inputFile, outputFile;
    bool applyGreyscale = false;
    bool applyThreshold = false;
    bool applyBrightness = false;
    int thresholdValue = -1;
    int brightnessValue = 0;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } else if (arg == "-t" || arg == "--threshold") {
            if (i + 1 < argc) {
                thresholdValue = std::stoi(argv[++i]);
                applyThreshold = true;
            } else {
                std::cerr << "Error: Missing threshold value.\n";
                return 1;
            }
        } else if (arg == "-b" || arg == "--brightness") {
            if (i + 1 < argc) {
                brightnessValue = std::stoi(argv[++i]);
                applyBrightness = true;
            } else {
                std::cerr << "Error: Missing brightness value.\n";
                return 1;
            }
        } else {
            outputFile = arg;  // Last argument should be output filename
        }
    }

    if (inputFile.empty() || outputFile.empty()) {
        std::cerr << "Error: Missing input or output file.\n";
        return 1;
    }

    // Load image
    Image img(inputFile);
    if (!img.getData()) {
        return 1;  // Image loading failed
    }

    // Apply filters in sequence
    if (applyGreyscale) {
        std::cout << "Applying greyscale filter...\n";
        Filter::applyGreyscale(img);
    }

    if (applyThreshold) {
        std::cout << "Applying threshold filter with value " << thresholdValue << "...\n";
        Filter::applyThreshold(img, thresholdValue);
    }

    if (applyBrightness) {
        std::cout << "Applying brightness filter with value " << brightnessValue << "...\n";
        Filter::applyBrightness(img, brightnessValue);
    }

    // Save the modified image
    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}