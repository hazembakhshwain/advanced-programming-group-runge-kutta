#include "Volume.h"
#include "stb_image.h"
#include "stb_image_write.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <cstring>  // Add this at the top of Volume.cpp

namespace fs = std::filesystem;

// Constructor: Load a 3D volume from a directory of ordered images
Volume::Volume(const std::string &directory, const std::string &filenamePrefix) : data(nullptr), width(0), height(0), depth(0), channels(0) {
    std::vector<std::string> fileList;
    for (const auto &entry : fs::directory_iterator(directory)) {
        std::string filePath = entry.path().string();
        std::string fileName = entry.path().filename().string();
        
        // Only include files that start with the given prefix
        if (fileName.rfind(filenamePrefix, 0) == 0) {
            fileList.push_back(filePath);
        }
    }
    std::sort(fileList.begin(), fileList.end()); // Ensure proper order

    if (fileList.empty()) {
        std::cerr << "Error: No matching images found in directory " << directory << std::endl;
        return;
    }

    // Load first image to get dimensions
    int imgWidth, imgHeight, imgChannels;
    unsigned char *imgData = stbi_load(fileList[0].c_str(), &imgWidth, &imgHeight, &imgChannels, 0);
    if (!imgData) {
        std::cerr << "Error loading image: " << fileList[0] << std::endl;
        return;
    }

    width = imgWidth;
    height = imgHeight;
    depth = fileList.size();
    channels = imgChannels;
    size_t dataSize = width * height * depth * channels;
    data = new unsigned char[dataSize];

    // Load all slices
    for (size_t i = 0; i < fileList.size(); ++i) {
        imgData = stbi_load(fileList[i].c_str(), &imgWidth, &imgHeight, &imgChannels, 0);
        if (!imgData) {
            std::cerr << "Error loading image: " << fileList[i] << std::endl;
            delete[] data;
            data = nullptr;
            return;
        }
        std::memcpy(data + (i * width * height * channels), imgData, width * height * channels);
        stbi_image_free(imgData);
    }
}


// Constructor: Create an empty volume
Volume::Volume(int width, int height, int depth, int channels)
    : width(width), height(height), depth(depth), channels(channels) {
    size_t dataSize = width * height * depth * channels;
    data = new unsigned char[dataSize](); // Initialize to zero
}

// Copy Constructor: (e.g., used by 3D Gaussian Blur)
Volume::Volume(const Volume& other)
    : width(other.width), height(other.height), depth(other.depth), channels(other.channels) {
    size_t dataSize = width * height * depth * channels;
    data = new unsigned char[dataSize];
    std::memcpy(data, other.data, dataSize);
}

// Assignment Operator
Volume& Volume::operator=(const Volume& other) {
    if (this == &other) { // prevent self-assignment
        return *this;
    }
    delete[] data; // free existing data
    width = other.width;
    height = other.height;
    depth = other.depth;
    channels = other.channels;
    size_t dataSize = width * height * depth * channels;
    data = new unsigned char[dataSize];
    std::memcpy(data, other.data, dataSize);
    return *this;
}

// Destructor
Volume::~Volume() {
    if (data) {
        delete[] data;
        data = nullptr; // prevent double free
    }
}

// Save the 3D volume as a series of images
void Volume::save(const std::string &directory) const {
    fs::create_directories(directory);
    for (int z = 0; z < depth; ++z) {
        std::string filename = directory + "/vol" + std::to_string(z) + ".png";
        stbi_write_png(filename.c_str(), width, height, channels,
                       data + (z * width * height * channels), width * channels);
    }
}

// Accessors
unsigned char* Volume::getData() const { return data; }
void Volume::setData(unsigned char *newData) {
    std::memcpy(data, newData, width * height * depth * channels);
}
int Volume::getWidth() const { return width; }
int Volume::getHeight() const { return height; }
int Volume::getDepth() const { return depth; }
int Volume::getChannels() const { return channels; }
void Volume::setChannels(int newChannels) { channels = newChannels; }

// Get a specific voxel value
unsigned char Volume::getVoxel(int x, int y, int z, int channel) const {
    if (x < 0 || x >= width || y < 0 || y >= height || z < 0 || z >= depth || channel < 0 || channel >= channels) {
        return 0;
    }
    return data[(z * width * height + y * width + x) * channels + channel];
}

// Set a specific voxel value
void Volume::setVoxel(int x, int y, int z, unsigned char value, int channel) {
    if (x < 0 || x >= width || y < 0 || y >= height || z < 0 || z >= depth || channel < 0 || channel >= channels) {
        return;
    }
    data[(z * width * height + y * width + x) * channels + channel] = value;
}


// Extract a sub-volume from the original volume
Volume Volume::extractSubVolume(int minZ, int maxZ) const {
    // Ensure bounds are within the valid depth range
    if (minZ < 0) minZ = 0;
    if (maxZ >= depth) maxZ = depth - 1;
    if (minZ > maxZ) {
        std::cerr << "Error: Invalid slab range (" << minZ << " to " << maxZ << ").\n";
        return Volume(width, height, 0, channels); // Return an empty volume
    }

    int newDepth = maxZ - minZ + 1;
    Volume subVolume(width, height, newDepth, channels);

    for (int z = minZ; z <= maxZ; ++z) {
        int srcOffset = z * width * height * channels;
        int destOffset = (z - minZ) * width * height * channels;
        std::memcpy(subVolume.getData() + destOffset, data + srcOffset, width * height * channels);
    }

    return subVolume;
}