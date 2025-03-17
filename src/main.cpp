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
        std::cerr << "Usage: " << argv[0] << " -i <input_image> -g <output_image>\n";
        return 1;
    }

    std::string inputFile, outputFile;
    bool applyGreyscale = false;
    bool applyNoise = false;
    float noiseAmount = 0.05f;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } else if ((arg == "-n" || arg == "--saltpepper") && i + 1 < argc) {
            applyNoise = true;
            std::string noiseStr = argv[++i];
            if (noiseStr.empty() || noiseStr.find_first_of("0123456789") == std::string::npos) {
                std::cerr << "Noise amount must be a numeric value.\n"; return 1;
            }
        
            // ensure the entered noise amount is valid
            size_t pos; double tempNoise = std::stod(noiseStr, &pos);
            if (pos != noiseStr.length()) {
                std::cerr << "Invalid characters in noise amount.\n"; return 1;
            } if (tempNoise < 0.0 || tempNoise > 100.0) {
                std::cerr << "Noise percentage must be between 0 and 100.\n"; return 1;
            }
            noiseAmount = tempNoise / 100.0; // convert to percentage

        } else {
            outputFile = arg;  // Last argument should be output file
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

    // Apply filters is specified
    if (applyGreyscale) {
        Filter::applyGreyscale(img);
    } else if (applyNoise) {
        Filter::applySaltPepperNoise(img, noiseAmount);
    }

    // Save the modified image
    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}