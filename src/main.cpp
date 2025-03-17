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
    char blurType = 0; // 1: Median, 2: Box, 3: Gaussian
    int blurSize; float blurStdev = 2.0f; // default stddev of 2

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } 
        /* --------------------Simple Filters--------------------*/
        else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } 
        /* --------------------Convolutional Filters for Image Blur--------------------*/
        else if (arg == "-r" || arg == "--blur") { // -r <type> <size> [<stdev>]
            std::string blurArg = argv[++i];  // Convert to std::string for safe comparison
            if (blurArg == "Median") {
                blurType = 1;
            } else if (blurArg == "Box") {
                blurType = 2;
            } else if (blurArg == "Gaussian") {
                blurType = 3;
                blurSize = std::stoi(argv[++i]);
                if (i + 2 < argc) blurStdev = std::stof(argv[++i]); // if not provided stdev, default to 2.0

            } else {
                std::cerr << "Invalid blur type. Must be one of: Median, Box or Gaussian.\n"; return 1;
            }
        }    
        else {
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
    } else if (blurType > 0) {
        if (blurType == 1) {
            // Filter::applyMedianBlur(img, blurSize);
        } else if (blurType == 2) {
            // Filter::applyBoxBlur(img, blurSize);
        } else if (blurType == 3) {
            Filter::applyGaussianBlur(img, blurSize, blurStdev);
        }
    }

    // Save the modified image
    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}