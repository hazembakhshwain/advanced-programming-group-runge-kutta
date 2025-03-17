/*
 * @Author: esemsc-tc324 tc324@ic.ac.uk
 * @Date: 2025-03-17 14:53:45
 * @LastEditors: esemsc-tc324 tc324@ic.ac.uk
 * @LastEditTime: 2025-03-17 15:15:29
 * @FilePath: /advanced-programming-group-runge-kutta/src/Filter.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef FILTER_H
#define FILTER_H

#include "Image.h"

class Filter {
public:
    static void applyGreyscale(Image &img);
    static void applyMedianBlur(Image &img, int kernelSize);
};

#endif