#ifndef VIDEO_H
#define VIDEO_H

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>
#include <map>
#include <functional>

// Filter chain structure
struct FilterChain {
    std::vector<char> filters;
    std::string name;
};

// Process video with real-time filters
void processVideo();

// Apply filter based on key
void applyFilter(const cv::Mat& src, cv::Mat& dst, char filterKey);

// Apply multiple filters in sequence
void applyFilterChain(const cv::Mat& src, cv::Mat& dst, const std::vector<char>& chain);

// Calculate and display FPS
void displayFPS(cv::Mat& frame, double fps);

// Detect faces and apply special effect
void applyFaceEffect(cv::Mat& frame, cv::CascadeClassifier& faceCascade);

#endif // VIDEO_H
