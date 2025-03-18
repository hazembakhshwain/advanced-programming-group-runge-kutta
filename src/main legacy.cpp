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

#include "Projection.h"

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: " << argv[0] 
                  << " -i <input_image> <filters> <output_image>\n";
        std::cerr << "  -i <input_image>: Specify input image file\n";
        std::cerr << "  -d <data_volume>: Specify input volume directory\n";
        std::cerr << "  -g, --greyscale: Apply greyscale filter\n";
        std::cerr << "  -b, --brightness <value>: Adjust brightness (-255 to 255)\n";
        std::cerr << "  -h, --histogram <type>: Apply histogram equalization (HSV, HSL)\n";
        std::cerr << "  -r, --blur <type> <size> [<stdev>]: Apply blur (Gaussian 5 2.0, Box 7, Median 3)\n";
        std::cerr << "  -e, --edge <type>: Apply edge detection (Sobel, Prewitt, Scharr, RobertsCross)\n";
        std::cerr << "  -p, --sharpen: Apply Laplacian sharpening\n";
        std::cerr << "  -n, --saltpepper <amount>: Add salt & pepper noise\n";
        std::cerr << "  -t, --threshold <value> <type>: Apply thresholding (e.g., 128 HSV, 64 HSL)\n";
        std::cerr << "  -s, --slice <plane> <constant>: Apply volume slicing (e.g., XZ 16, YZ 16)\n";
        std::cerr << "  -p, --projection <type>: Apply volume projection (e.g., MIP, MinIP, meanAIP, medianAIP)\n";
        return 1;
    }

    std::string inputFile, outputFile;
    std::string volumeDirectory;
    bool isVolumeProcessing = false;

    // Image processing flags
    bool applyGreyscale = false, applyHistogram = false, applySharpen = false;
    bool applyThreshold = false, applyBrightness = false, applySaltPepper = false;
    bool applyBlur = false, applyEdgeDetection = false, applySlicing = false;
    int brightnessValue = 0, thresholdValue = -1, saltPepperAmount = 0;
    int blurSize = 3;
    float gaussianBlurStdev = 2.0f;
    std::string blurType, edgeType, thresholdType;
    std::string histogramType="HSV";
    std::string slicePlane, projectionType;
    int sliceConstant = -1;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-d" && i + 1 < argc) {
            volumeDirectory = argv[++i];
            isVolumeProcessing = true;
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        } else if (arg == "-b" || arg == "--brightness") {
            if (i + 1 < argc) {
                brightnessValue = std::stoi(argv[++i]);
                applyBrightness = true;
            }
        } else if (arg == "-h" || arg == "--histogram") {
            if (i + 1 < argc) {
                histogramType = argv[++i];
                applyHistogram = true;
            }
        } else if (arg == "-r" || arg == "--blur") {
            if (i + 2 < argc) {
                blurType = argv[++i];
                blurSize = std::stoi(argv[++i]);
                if (blurType == "Gaussian" && i + 2 < argc) {
                    gaussianBlurStdev = std::stof(argv[++i]);
                }
                applyBlur = true;
            }
        } else if (arg == "-e" || arg == "--edge") {
            if (i + 1 < argc) {
                edgeType = argv[++i];
                applyEdgeDetection = true;
            }
        } else if (arg == "-p" || arg == "--sharpen") {
            applySharpen = true;
        } else if (arg == "-n" || arg == "--saltpepper") {
            if (i + 1 < argc) {
                saltPepperAmount = std::stoi(argv[++i]);
                applySaltPepper = true;
            }
        } else if (arg == "-t" || arg == "--threshold") {
            if (i + 2 < argc) {
                thresholdValue = std::stoi(argv[++i]);
                thresholdType = argv[++i];
                applyThreshold = true;
            }
        } else if (arg == "-s" || arg == "--slice") {
            if (i + 2 < argc) {
                slicePlane = argv[++i];
                sliceConstant = std::stoi(argv[++i]);
                applySlicing = true;
            } else {
                std::cerr << "Error: Missing slice constant.\n";
                return 1;
            }
        }
        else if (arg == "-P" || arg == "--projection") {
            if (i + 2 < argc) {
                projectionType = argv[++i];
                Volume vol(volumeDirectory);

                if (!vol.getData()) {
                    std::cerr << "Failed to load volume for projection.\n";
                    return 1;
                }
                outputFile = argv[++i];
                int minZ = 1, maxZ = 0;
                if (i + 2 < argc) {
                    minZ = std::stoi(argv[++i]);
                    maxZ = std::stoi(argv[++i]);
                }
                std::unique_ptr<Image> projImage =
                    Projection::orthographicProjection(vol, projectionType, minZ, maxZ);
                // Save
                if (projImage && projImage->getData()) {
                    projImage->save(outputFile);
                    std::cout << "Saved " << projectionType
                        << " projection to " << outputFile << "\n";
                }
                else {
                    std::cerr << "Projection failed or empty result.\n";
                }
            }
            else {
                std::cerr << "Error: Missing parameters for projection. "
                    << "Usage: -P <type> <output_file> [<minZ> <maxZ>]\n";
                return 1;
            }
        } else {
            outputFile = arg;
        }
    }

    if ((inputFile.empty() && volumeDirectory.empty()) || outputFile.empty()) {
        std::cerr << "Error: Missing input or output file.\n";
        return 1;
    }

    if (!isVolumeProcessing) { // IMAGE PROCESSING
        Image img(inputFile);
        if (!img.getData()) {
            return 1;
        }
        
        if (applyGreyscale) Filter::applyGreyscale(img);
        if (applyBrightness) Filter::applyBrightness(img, brightnessValue);
        //implement applyHistogramEqualization
        if (applyHistogram) Filter::applyHistogramEqualization(img, histogramType);
        if (applyBlur) {
            if (blurType == "Gaussian") Filter::applyGaussianBlur(img, blurSize, gaussianBlurStdev);
            else if (blurType == "Box") Filter::applyBoxBlur(img, blurSize);
            else if (blurType == "Median") Filter::applyMedianBlur(img, blurSize);
        }
        if (applyEdgeDetection) Filter::applyEdgeDetection(img, edgeType);
        if (applySharpen) Filter::applySharpening(img);
        if (applySaltPepper) Filter::applySaltPepperNoise(img, saltPepperAmount);
        if (applyThreshold) Filter::applyThreshold(img, thresholdValue, thresholdType);
        
        img.save(outputFile);
    }
    else { // VOLUME PROCESSING
        Volume vol(volumeDirectory);
        if (!vol.getData()) {
            std::cerr << "Failed to load volume." << std::endl;
            return 1;
        }

        if (applyBlur) {
            if (blurType == "Gaussian") Filter::applyGaussianBlur3D(vol, blurSize, gaussianBlurStdev);
            else if (blurType == "Median") Filter::applyMedianBlur3D(vol, blurSize);

            vol.save(outputFile);
        }
        if (applySlicing) {
            std::unique_ptr<Image> slice;
            if (slicePlane == "XY") {
                slice = Slice::extractXY(vol, sliceConstant-1);
            } else if (slicePlane == "XZ") {
                slice = Slice::extractXZ(vol, sliceConstant-1);
            } else if (slicePlane == "YZ") {
                slice = Slice::extractYZ(vol, sliceConstant-1);
            }
            if (slice) {
                slice->save(outputFile);
                std::cout << "Saved slice " << slicePlane << " at " << sliceConstant << " to " << outputFile << "\n";
            }
            // SLICING FUNCTIONS SAVES THE IMAGE INTERNALLY
            // Image img();
            // img.save(outputFile);
        }
    }
    
    std::cout << "Processing complete: " << outputFile << "\n";
    return 0;
}