/*
 * @Author: esemsc-tc324 tc324@ic.ac.uk
 * @Date: 2025-03-17 14:53:45
 * @LastEditors: esemsc-tc324 tc324@ic.ac.uk
 * @LastEditTime: 2025-03-17 15:12:41
 * @FilePath: /advanced-programming-group-runge-kutta/src/main.cpp
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
//./build/APImageFilters -i Images/tienshan.png -g output.png  // A minimal example file showing how to include the stb image headers,
// and how to read and write image files using these headers.
//
// Compilation with (e.g.): g++-14 main.cpp -o main
//
// Written by T.M. Davison (2023-25)

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>

#include "Image.h"
#include "Filter.h"
// #include "Volume.h"
// #include "Projection.h"
// #include "Slice.h"

#include <string>

int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cerr << "Usage: " << argv[0] << " -i <input_image> -o <output_image> [-m <kernelSize>] [-g]\n";
        return 1;
    }

    std::string inputFile, outputFile;
    bool applyGreyscale = false;
    bool applyMedian = false;
    int kernelSize = 3; // 默认核大小

    // 解析命令行参数
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        } else if (arg == "-m" && i + 1 < argc) {
            applyMedian = true;
            kernelSize = std::stoi(argv[++i]);
        } else if (arg == "-g" || arg == "--greyscale") {
            applyGreyscale = true;
        }
    }

    if (inputFile.empty() || outputFile.empty()) {
        std::cerr << "Error: Missing input or output file.\n";
        return 1;
    }

    // 加载图像
    Image img(inputFile);
    if (!img.getData()) {
        return 1;  // 图像加载失败
    }

    // 如果指定了灰度转换，则先进行灰度处理
    if (applyGreyscale) {
        Filter::applyGreyscale(img);
    }

    // 如果指定了中值滤波，则应用中值滤波
    if (applyMedian) {
        Filter::applyMedianBlur(img, kernelSize);
    }

    // 保存处理后的图像
    img.save(outputFile);
    std::cout << "Processed image saved to " << outputFile << std::endl;

    return 0;
}