#ifndef IMGDISPLAY_H
#define IMGDISPLAY_H

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

// Load images from disk
bool loadImages(const std::vector<std::string>& filenames, std::vector<cv::Mat>& images);

// Display images in separate windows
void displayImages(const std::vector<cv::Mat>& images, const std::vector<std::string>& windowNames);

// Save image to disk
bool saveImage(const std::string& filename, const cv::Mat& image);

#endif // IMGDISPLAY_H
