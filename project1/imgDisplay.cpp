#include "imgDisplay.h"
#include <iostream>

// Load images from disk
bool loadImages(const std::vector<std::string>& filenames, std::vector<cv::Mat>& images) {
    images.clear();

    for (const auto& filename : filenames) {
        cv::Mat img = cv::imread(filename);

        if (img.empty()) {
            std::cerr << "Error: Could not load image " << filename << std::endl;
            return false;
        }

        images.push_back(img);
        std::cout << "Loaded: " << filename << " (" << img.cols << "x" << img.rows << ")" << std::endl;
    }

    return true;
}

// Display images in separate windows
void displayImages(const std::vector<cv::Mat>& images, const std::vector<std::string>& windowNames) {
    if (images.size() != windowNames.size()) {
        std::cerr << "Error: Number of images and window names must match" << std::endl;
        return;
    }

    // Position windows in a grid so they don't overlap
    int xOffset = 0;
    int yOffset = 0;

    for (size_t i = 0; i < images.size(); i++) {
        cv::namedWindow(windowNames[i], cv::WINDOW_AUTOSIZE);
        cv::imshow(windowNames[i], images[i]);

        // Position windows
        cv::moveWindow(windowNames[i], xOffset, yOffset);
        xOffset += 400; // Move next window to the right
        if (xOffset > 1200) { // Start new row after 3 windows
            xOffset = 0;
            yOffset += 400;
        }
    }

    std::cout << "Press any key in any window to continue..." << std::endl;
    cv::waitKey(0);
    cv::destroyAllWindows();

    // Small delay to ensure windows are closed properly
    cv::waitKey(100);
}

// Save image to disk
bool saveImage(const std::string& filename, const cv::Mat& image) {
    if (image.empty()) {
        std::cerr << "Error: Cannot save empty image" << std::endl;
        return false;
    }

    if (cv::imwrite(filename, image)) {
        std::cout << "Image saved: " << filename << std::endl;
        return true;
    } else {
        std::cerr << "Error: Could not save image " << filename << std::endl;
        return false;
    }
}
