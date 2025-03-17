// src/main.cpp
// A minimal example file showing how to include the stb image headers,
// and how to read and write image files using these headers.
//
// Compilation with (e.g.): cmake --build build
//
// Written by T.M. Davison (2023-25), modified for thresholding and box blur [Your Group Name]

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
        std::cerr << "Usage: " << argv[0] << " -i <input_image> -g <output_image> [-b <kernel_size>]\n";
        std::cerr << "  -i: Input image file\n";
        std::cerr << "  -g: Output image file\n";
        std::cerr << "  -b: Apply box blur with specified kernel size (odd number, e.g., 3)\n";
        return 1;
    }

    std::string inputFile, outputFile;
    bool applyGreyscale = false;
    bool applyBoxBlur = false;
    int kernelSize = 3; // Default kernel size

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } else if (arg == "-b" || arg == "--boxblur") {
            if (i + 1 < argc) {
                kernelSize = std::atoi(argv[++i]);
                applyBoxBlur = true;
            }
        } else {
            outputFile = arg; // Last argument should be output file
        }
    }

    if (inputFile.empty() || outputFile.empty()) {
        std::cerr << "Error: Missing input or output file.\n";
        return 1;
    }

    // Load image
    Image img(inputFile);
    if (!img.getData()) {
        return 1; // Image loading failed
    }

    std::cout << "Image loaded with size " << img.getWidth() << " x " << img.getHeight()
              << " with " << img.getChannels() << " channel(s)." << std::endl;

    // Apply filters
    if (applyGreyscale) {
        Filter::applyGreyscale(img);
        std::cout << "Applied greyscale filter." << std::endl;
    }
    if (applyBoxBlur) {
        Filter::applyBoxBlur(img, kernelSize);
        std::cout << "Applied box blur with kernel size " << kernelSize << "." << std::endl;
    }

    // Save the modified image
    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}