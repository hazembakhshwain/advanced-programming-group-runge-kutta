// src/Image.h
#ifndef IMAGE_H
#define IMAGE_H

#include <string>

class Image {
public:
    Image(const std::string &filename);
    ~Image();

    void save(const std::string &filename);
    unsigned char* getData() const;
    void setData(unsigned char *newData);
    int getWidth() const;
    int getHeight() const;
    int getChannels() const;
    void setChannels(int newChannels);

    void convertToHSV();
    void convertToRGBFromHSV();
    void convertToHSL();
    void convertToRGBFromHSL();

    Image(int width, int height, int channels); // New constructor

private:
    int width;
    int height;
    int channels;
    unsigned char* data;
};

#endif