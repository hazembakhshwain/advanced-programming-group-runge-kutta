#include "Slice.h"
#include <iostream>
#include <memory>

// Extract XY slice at given zIndex
std::unique_ptr<Image> Slice::extractXY(const Volume& volume, int zIndex) {
    if (zIndex < 0 || zIndex >= volume.getDepth()) {
        std::cerr << "Error: zIndex out of range." << std::endl;
        return std::make_unique<Image>(0, 0, volume.getChannels());
    }

    int width = volume.getWidth();
    int height = volume.getHeight();
    int channels = volume.getChannels();
    auto slice = std::make_unique<Image>(width, height, channels);
    std::cout << "Extracting XY slice at z=" << zIndex << "...\n";

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                slice->getData()[(y * width + x) * channels + c] = 
                    volume.getVoxel(x, y, zIndex, c);
            }
        }
    }
    // std::cout << "Finished extracting XY slice." << std::endl;
    return slice;
}

// Extract XZ slice at given yIndex
std::unique_ptr<Image> Slice::extractXZ(const Volume& volume, int yIndex) {
    if (yIndex < 0 || yIndex >= volume.getHeight()) {
        std::cerr << "Error: yIndex out of range." << std::endl;
        return std::make_unique<Image>(0, 0, volume.getChannels());
    }

    int width = volume.getWidth();
    int depth = volume.getDepth();
    int channels = volume.getChannels();
    auto slice = std::make_unique<Image>(width, depth, channels);
    std::cout << "Extracting XZ slice at y=" << yIndex << "...\n";

    for (int z = 0; z < depth; ++z) {
        for (int x = 0; x < width; ++x) {
            for (int c = 0; c < channels; ++c) {
                slice->getData()[(z * width + x) * channels + c] = 
                    volume.getVoxel(x, yIndex, z, c);
            }
        }
    }
    // std::cout << "Finished extracting XZ slice." << std::endl;
    return slice;
}

// Extract YZ slice at given xIndex
std::unique_ptr<Image> Slice::extractYZ(const Volume& volume, int xIndex) {
    if (xIndex < 0 || xIndex >= volume.getWidth()) {
        std::cerr << "Error: xIndex out of range." << std::endl;
        return std::make_unique<Image>(0, 0, volume.getChannels());
    }

    int height = volume.getHeight();
    int depth = volume.getDepth();
    int channels = volume.getChannels();
    auto slice = std::make_unique<Image>(height, depth, channels);
    std::cout << "Extracting YZ slice at x=" << xIndex << "...\n";

    for (int z = 0; z < depth; ++z) {
        for (int y = 0; y < height; ++y) {
            for (int c = 0; c < channels; ++c) {
                slice->getData()[(z * height + y) * channels + c] = 
                    volume.getVoxel(xIndex, y, z, c);
            }
        }
    }
    // std::cout << "Finished extracting YZ slice." << std::endl;
    return slice;
}