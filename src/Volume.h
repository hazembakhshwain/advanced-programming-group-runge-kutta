#ifndef VOLUME_H
#define VOLUME_H

#include <string>

class Volume {
public:
    // Constructors & Destructor
    Volume(const std::string &filename, const std::string &filenamePrefix); // Load from file
    Volume(int width, int height, int depth, int channels); // Create empty volume
    Volume(const Volume& other); // Copy constructor
    ~Volume();

     // Assignment Operator Overloading
     Volume& operator=(const Volume& other);

    // Save volume data
    void save(const std::string &filename) const;
    
    // Accessors
    unsigned char* getData() const;
    void setData(unsigned char *newData);
    int getWidth() const;
    int getHeight() const;
    int getDepth() const;
    int getChannels() const;
    void setChannels(int newChannels);
    
    // Voxel access
    unsigned char getVoxel(int x, int y, int z, int channel = 0) const;
    void setVoxel(int x, int y, int z, unsigned char value, int channel = 0);

    // Extract a sub-volume (thin slab) between minZ and maxZ
    Volume extractSubVolume(int minZ, int maxZ) const;

private:
    int width;
    int height;
    int depth;
    int channels;
    unsigned char* data;
};

#endif
