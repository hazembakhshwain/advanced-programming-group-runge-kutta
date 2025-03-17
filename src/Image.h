#ifndef IMAGE_H
#define IMAGE_H

// #include "stb_image.h"
// #include "stb_image_write.h"
#include <string>

class Image {
private:
    unsigned char *data;
    int width, height, channels;

public:
    Image(const std::string &filename);
    ~Image();
    
    void save(const std::string &filename);
    unsigned char* getData();
    int getWidth() const;
    int getHeight() const;
    int getChannels() const;
    void setChannels(int newChannels);
};

#endif