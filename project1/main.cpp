#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include "imgDisplay.h"
#include "filters.h"
#include "video.h"

void testStaticImages() {
    std::cout << "\n=== Testing Static Images ===" << std::endl;
    std::cout << "Loading test images..." << std::endl;

    std::vector<std::string> imageFiles = {
        "../test_images/image1.jpeg",
        "../test_images/image2.jpeg",
        "../test_images/image3.jpeg"
    };

    std::vector<cv::Mat> images;
    if (!loadImages(imageFiles, images)) {
        std::cerr << "\nERROR: Could not load all images!" << std::endl;
        return;
    }

    std::cout << "\nApplying all filters to image 1...\n" << std::endl;
    cv::Mat testImage = images[0];

    // Apply all filters
    cv::Mat grayImage, blurredImage, sobelXImage, sobelYImage, edgeImage, sepiaImage;

    std::cout << "  → Converting to grayscale..." << std::endl;
    applyGrayscale(testImage, grayImage);

    std::cout << "  → Applying Gaussian blur..." << std::endl;
    applyGaussianBlur(testImage, blurredImage);

    std::cout << "  → Applying Sobel X..." << std::endl;
    applySobelX(testImage, sobelXImage);

    std::cout << "  → Applying Sobel Y..." << std::endl;
    applySobelY(testImage, sobelYImage);

    std::cout << "  → Computing edge magnitude..." << std::endl;
    applyEdgeMagnitude(testImage, edgeImage);

    std::cout << "  → Applying sepia tone..." << std::endl;
    applyCustomFilter(testImage, sepiaImage);

    // Display all results
    std::vector<cv::Mat> allResults = {
        testImage, grayImage, blurredImage, sobelXImage,
        sobelYImage, edgeImage, sepiaImage
    };

    std::vector<std::string> windowNames = {
        "1. Original", "2. Grayscale", "3. Gaussian Blur",
        "4. Sobel X", "5. Sobel Y", "6. Edge Magnitude", "7. Sepia"
    };

    std::cout << "\nDisplaying all filters (Press any key)..." << std::endl;
    displayImages(allResults, windowNames);

    // Save results
    std::cout << "\nSaving results..." << std::endl;
    saveImage("output_grayscale.jpg", grayImage);
    saveImage("output_blur.jpg", blurredImage);
    saveImage("output_sobel_x.jpg", sobelXImage);
    saveImage("output_sobel_y.jpg", sobelYImage);
    saveImage("output_edges.jpg", edgeImage);
    saveImage("output_sepia.jpg", sepiaImage);

    std::cout << "\n✓ All filters tested successfully!" << std::endl;
}

int main() {
    std::cout << "======================================" << std::endl;
    std::cout << " Computer Vision Project 1" << std::endl;
    std::cout << " Real-Time Video Filtering" << std::endl;
    std::cout << "======================================" << std::endl;
    std::cout << "OpenCV Version: " << CV_VERSION << std::endl;

    std::cout << "\nWhat would you like to do?" << std::endl;
    std::cout << "  1 - Test filters on static images" << std::endl;
    std::cout << "  2 - Real-time video processing (webcam)" << std::endl;
    std::cout << "  3 - Both (images first, then video)" << std::endl;
    std::cout << "\nEnter choice (1-3): ";

    int choice;
    std::cin >> choice;

    switch(choice) {
        case 1:
            testStaticImages();
            break;
        case 2:
            processVideo();
            break;
        case 3:
            testStaticImages();
            std::cout << "\n\nPress Enter to start video processing..." << std::endl;
            std::cin.ignore();
            std::cin.get();
            processVideo();
            break;
        default:
            std::cout << "Invalid choice. Starting video processing..." << std::endl;
            processVideo();
            break;
    }

    std::cout << "\n=== Program Complete ===" << std::endl;
    std::cout << "\n✓ What we implemented:" << std::endl;
    std::cout << "  1. Grayscale conversion (manual)" << std::endl;
    std::cout << "  2. 2D Convolution engine" << std::endl;
    std::cout << "  3. Gaussian blur (5x5)" << std::endl;
    std::cout << "  4. Sobel edge detection (X, Y, magnitude)" << std::endl;
    std::cout << "  5. Custom sepia filter" << std::endl;
    std::cout << "  6. Real-time video processing" << std::endl;
    std::cout << "  7. Keyboard controls & FPS display" << std::endl;
    std::cout << "  8. Face detection with 5 creative filters" << std::endl;
    std::cout << "  9. Filter chaining & save/load presets" << std::endl;
    std::cout << "\n💡 TIP: Try the face filters!" << std::endl;
    std::cout << "  - Press 'f' to enable face detection" << std::endl;
    std::cout << "  - Press 'n' to cycle through modes:" << std::endl;
    std::cout << "    Blur → Pixelate → Cartoon → Color Swap → Sepia" << std::endl;
    std::cout << "  - All implemented locally (no external APIs!)" << std::endl;

    return 0;
}
