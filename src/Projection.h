#ifndef PROJECT_H
#define PROJECT_H

#include <string>
#include <memory>
#include "Volume.h"
#include "Image.h"

class Projection {
public:
    static std::unique_ptr<Image> orthographicProjection(const Volume& volume, const std::string& type, int minZ, int maxZ);
};

#endif
