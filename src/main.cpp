// ./build/APImageFilters -i Images/tienshan.png -g output.png  // A minimal example file showing how to include the stb image headers,
// and how to read and write image files using these headers.
//
// Compilation with (e.g.): g++-14 main.cpp -o main
//
// Written by T.M. Davison (2023-25)

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>

#include "Image.h"
#include "Filter.h"
// #include "Volume.h"
// #include "Projection.h"
// #include "Slice.h"

#include <string>


int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] << " -i <input_image> [-g] [-t <threshold>] [-b <brightness>] [-n <percentage>] <output_image>\n";
        return 1;
    }

    std::string inputFile, outputFile;
    bool applyGreyscale = false, applyThreshold = false, applyBrightness = false, applySaltPepper = false;
    int thresholdValue = -1, brightnessValue = 0;
    float noisePercentage = 0.0f;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } else if (arg == "-t" || arg == "--threshold") {
            thresholdValue = std::stoi(argv[++i]);
            applyThreshold = true;
        } else if (arg == "-b" || arg == "--brightness") {
            brightnessValue = std::stoi(argv[++i]);
            applyBrightness = true;
        } else if (arg == "-n" || arg == "--saltpepper") {
            noisePercentage = std::stof(argv[++i]) / 100.0f;
            applySaltPepper = true;
        } else {
            outputFile = arg;
        }
    }

    Image img(inputFile);
    if (!img.getData()) return 1;

    if (applyGreyscale) Filter::applyGreyscale(img);
    if (applyThreshold) Filter::applyThreshold(img, thresholdValue);
    if (applyBrightness) Filter::applyBrightness(img, brightnessValue);
    if (applySaltPepper) Filter::applySaltPepperNoise(img, noisePercentage);

    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}