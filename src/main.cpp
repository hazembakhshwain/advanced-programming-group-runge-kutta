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
#include "Volume.h"

#include "Slice.h"
#include "Volume.h"
#include "Slice.h"
#include <iostream>
#include <memory>
#include "Volume.h"
#include "Slice.h"
#include <iostream>
#include <memory>

int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cerr << "Usage: " << argv[0] << " <volume_dir> <zIndex> <yIndex> <xIndex> <output_dir>\n";
        return 1;
    }

    std::string volumeDir = argv[1];
    int zIndex = std::stoi(argv[2]);
    int yIndex = std::stoi(argv[3]);
    int xIndex = std::stoi(argv[4]);
    std::string outputDir = argv[5];

    Volume vol(volumeDir);
    if (!vol.getData()) {
        std::cerr << "Failed to load volume." << std::endl;
        return 1;
    }

    std::cout << "Volume loaded: "
              << vol.getWidth() << "x"
              << vol.getHeight() << "x"
              << vol.getDepth() << " with "
              << vol.getChannels() << " channels.\n";

    // Extract and save slices
    std::unique_ptr<Image> sliceXY = Slice::extractXY(vol, zIndex);
    std::unique_ptr<Image> sliceXZ = Slice::extractXZ(vol, yIndex);
    std::unique_ptr<Image> sliceYZ = Slice::extractYZ(vol, xIndex);

    std::cout << "Extracted slices: \n";
    if (sliceXY) {
        std::cout << "XY Slice at z=" << zIndex << " (" << sliceXY->getWidth() << "x" << sliceXY->getHeight() << ")\n";
        sliceXY->save(outputDir + "/sliceXY.png");
    }
    if (sliceXZ) {
        std::cout << "XZ Slice at y=" << yIndex << " (" << sliceXZ->getWidth() << "x" << sliceXZ->getHeight() << ")\n";
        sliceXZ->save(outputDir + "/sliceXZ.png");
    }
    if (sliceYZ) {
        std::cout << "YZ Slice at x=" << xIndex << " (" << sliceYZ->getWidth() << "x" << sliceYZ->getHeight() << ")\n";
        sliceYZ->save(outputDir + "/sliceYZ.png");
    }

    return 0;
}