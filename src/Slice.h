#ifndef SLICE_H
#define SLICE_H

#include "Volume.h"
#include "Image.h"
#include <memory>

class Slice {
public:
    // Extract a 2D slice from a 3D volume
    static std::unique_ptr<Image> extractXY(const Volume& volume, int zIndex);
    static std::unique_ptr<Image> extractXZ(const Volume& volume, int yIndex);
    static std::unique_ptr<Image> extractYZ(const Volume& volume, int xIndex);
};

#endif