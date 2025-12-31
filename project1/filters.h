#ifndef FILTERS_H
#define FILTERS_H

#include <opencv2/opencv.hpp>

// Convert BGR image to grayscale manually
void applyGrayscale(const cv::Mat& src, cv::Mat& dst);

// Apply 5x5 Gaussian blur using custom convolution
void applyGaussianBlur(const cv::Mat& src, cv::Mat& dst);

// Apply Sobel X filter (horizontal edges)
void applySobelX(const cv::Mat& src, cv::Mat& dst);

// Apply Sobel Y filter (vertical edges)
void applySobelY(const cv::Mat& src, cv::Mat& dst);

// Apply edge magnitude (combines Sobel X and Y)
void applyEdgeMagnitude(const cv::Mat& src, cv::Mat& dst);

// Custom creative filter - Sepia tone effect
void applyCustomFilter(const cv::Mat& src, cv::Mat& dst);

#endif // FILTERS_H
