#ifndef FILTER2D_H
#define FILTER2D_H

#include <opencv2/opencv.hpp>

// Apply a 2D convolution to an image
// src: input image
// dst: output image
// kernel: convolution kernel
void applyConvolution(const cv::Mat& src, cv::Mat& dst, const cv::Mat& kernel);

#endif // FILTER2D_H
