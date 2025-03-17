#include "Image.h"
#include <iostream>
#include "stb_image.h"
#include "stb_image_write.h"

Image::Image(const std::string &filename) {
    data = stbi_load(filename.c_str(), &width, &height, &channels, 0);
    if (!data) {
        std::cerr << "Failed to load image: " << filename << std::endl;
    }
}

Image::~Image() {
    stbi_image_free(data);
}

void Image::save(const std::string &filename) {
    if (!data) {
        std::cerr << "No image data to save." << std::endl;
        return;
    }
    stbi_write_png(filename.c_str(), width, height, channels, data, width * channels);
}

unsigned char* Image::getData() {
    return data;
}

int Image::getWidth() const {
    return width;
}

int Image::getHeight() const {
    return height;
}

int Image::getChannels() const {
    return channels;
}

void Image::setChannels(int newChannels) {
    channels = newChannels;
}