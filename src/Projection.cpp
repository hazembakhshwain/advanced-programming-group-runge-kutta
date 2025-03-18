#include "Projection.h"
#include <algorithm>
#include <numeric>
#include <cmath>
#include <iostream>
#include <vector>

//std::unique_ptr<Image> Projection::orthographicProjection(const Volume& volume, const std::string& type) {
//    // Get width, height, depth, channels
//    int width = volume.getWidth();
//    int height = volume.getHeight();
//    int depth = volume.getDepth();
//    int channels = volume.getChannels();
//
//    // Store the output
//    auto result = std::make_unique<Image>(width, height, channels);
//
//    // Iterate 2D (x, y)
//    for (int y = 0; y < height; ++y) {
//        for (int x = 0; x < width; ++x) {
//
//            // Iterate all channels
//            for (int c = 0; c < channels; ++c) {
//                std::vector<unsigned char> values;
//                values.reserve(depth);
//                for (int z = 0; z < depth; ++z) {
//                    unsigned char voxelValue = volume.getVoxel(x, y, z, c);
//                    values.push_back(voxelValue);
//                }
//
//                // Get projection type
//                unsigned char projectedValue = 0;
//
//                // Maximum intensity projection, MIP
//                if (type == "MIP") {
//                    projectedValue = *std::max_element(values.begin(), values.end());
//                }
//                // Minimum intensity projection, MinIP
//                else if (type == "MinIP") {
//                    projectedValue = *std::min_element(values.begin(), values.end());
//                }
//                // Mean intensity projection, meanAIP
//                else if (type == "meanAIP") {
//                    double sum = std::accumulate(values.begin(), values.end(), 0.0);
//                    double mean = sum / static_cast<double>(values.size());
//                    projectedValue = static_cast<unsigned char>(std::round(mean));
//                }
//                // Median AIP
//                else if (type == "medianAIP") {
//                    std::sort(values.begin(), values.end());
//                    size_t mid = values.size() / 2;
//                    if (values.size() % 2 == 0) {
//                        // Even number
//                        double median = (values[mid - 1] + values[mid]) / 2.0;
//                        projectedValue = static_cast<unsigned char>(std::round(median));
//                    }
//                    else {
//                        // Odd number
//                        projectedValue = values[mid];
//                    }
//                }
//                else {
//                    // Default
//                    projectedValue = *std::max_element(values.begin(), values.end());
//                }
//
//                // Write to new image
//                result->getData()[(y * width + x) * channels + c] = projectedValue;
//            }
//        }
//    }
//
//    // Return
//    return result;
//}



std::unique_ptr<Image> Projection::orthographicProjection(
    const Volume& volume,
    const std::string& type,
    int minZ,
    int maxZ)
{
    // Get width, height, depth, channels
    int width = volume.getWidth();
    int height = volume.getHeight();
    int depth = volume.getDepth();
    int channels = volume.getChannels();

    // Determine slab boundaries (user input is 1-indexed)
    if (startZ < 1 || startZ > endZ || endZ > depth) {
        std::cerr << "Error: Invalid range." << std::endl;
    }
    int startZ = minZ - 1;
    int endZ = maxZ - 1;

    // Check boundaries
    if (startZ > endZ) {
        std::cerr << "Error: Invalid slab range. Using entire volume instead." << std::endl;
        startZ = 0;
        endZ = depth - 1;
    }

    // Create the output image
    auto result = std::make_unique<Image>(width, height, channels);

    // Iterate 2D (x, y)
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // Iterate over all channels
            for (int c = 0; c < channels; ++c) {
                std::vector<unsigned char> values;
                // Reserve space for the slab slices
                values.reserve(endZ - startZ + 1);
                for (int z = startZ; z <= endZ; ++z) {
                    unsigned char voxelValue = volume.getVoxel(x, y, z, c);
                    values.push_back(voxelValue);
                }

                // Get projection type
                unsigned char projectedValue = 0;

                // Maximum intensity projection, MIP
                if (type == "MIP") {
                    projectedValue = *std::max_element(values.begin(), values.end());
                }
                // Minimum intensity projection, MinIP
                else if (type == "MinIP") {
                    projectedValue = *std::min_element(values.begin(), values.end());
                }
                // Mean intensity projection, AIP
                else if (type == "AIP") {
                    double sum = std::accumulate(values.begin(), values.end(), 0.0);
                    double mean = sum / static_cast<double>(values.size());
                    projectedValue = static_cast<unsigned char>(std::round(mean));
                }
                // Median AIP
                else if (type == "medianAIP") {
                    std::sort(values.begin(), values.end());
                    size_t mid = values.size() / 2;
                    if (values.size() % 2 == 0) {
                        // Even number
                        double median = (values[mid - 1] + values[mid]) / 2.0;
                        projectedValue = static_cast<unsigned char>(std::round(median));
                    }
                    else {
                        // Odd number
                        projectedValue = values[mid];
                    }
                }
                else {
                    // Default to MIP
                    projectedValue = *std::max_element(values.begin(), values.end());
                }

                // Write projected value to output image
                result->getData()[(y * width + x) * channels + c] = projectedValue;
            }
        }
    }

    return result;
}

