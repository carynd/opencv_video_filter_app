#include "filters.h"
#include "filter2D.h"
#include <cmath>

// A. Grayscale Conversion
// Formula: Gray = 0.299*R + 0.587*G + 0.114*B
void applyGrayscale(const cv::Mat& src, cv::Mat& dst) {
    dst = cv::Mat::zeros(src.rows, src.cols, CV_8UC1);

    for (int y = 0; y < src.rows; y++) {
        for (int x = 0; x < src.cols; x++) {
            // Get BGR values
            cv::Vec3b pixel = src.at<cv::Vec3b>(y, x);
            uchar blue = pixel[0];
            uchar green = pixel[1];
            uchar red = pixel[2];

            // Apply grayscale formula
            uchar gray = static_cast<uchar>(0.299 * red + 0.587 * green + 0.114 * blue);

            // Set grayscale value
            dst.at<uchar>(y, x) = gray;
        }
    }
}

// B. 5x5 Gaussian Blur
// This smooths/blurs the image using a Gaussian kernel
void applyGaussianBlur(const cv::Mat& src, cv::Mat& dst) {
    // Define the 5x5 Gaussian kernel
    // This is the exact kernel from the assignment
    float gaussianData[25] = {
        1,  4,  6,  4,  1,
        4,  16, 24, 16, 4,
        6,  24, 36, 24, 6,
        4,  16, 24, 16, 4,
        1,  4,  6,  4,  1
    };

    // Create kernel matrix and normalize by 1/256
    cv::Mat kernel(5, 5, CV_32F, gaussianData);
    kernel = kernel / 256.0;

    // Apply our custom 2D convolution
    applyConvolution(src, dst, kernel);
}

// C. Sobel X Filter (detects horizontal edges)
void applySobelX(const cv::Mat& src, cv::Mat& dst) {
    // Convert to grayscale first if color image
    cv::Mat gray;
    if (src.channels() == 3) {
        applyGrayscale(src, gray);
    } else {
        gray = src.clone();
    }

    // Define Sobel X kernel (detects vertical edges)
    float sobelXData[9] = {
        -1, 0, 1,
        -2, 0, 2,
        -1, 0, 1
    };
    cv::Mat kernel(3, 3, CV_32F, sobelXData);

    // Apply convolution
    cv::Mat gradient;
    applyConvolution(gray, gradient, kernel);

    // Convert to absolute values and scale for visibility
    dst = cv::Mat::zeros(gradient.size(), CV_8UC1);
    for (int y = 0; y < gradient.rows; y++) {
        for (int x = 0; x < gradient.cols; x++) {
            // Get absolute value and scale
            int val = std::abs(static_cast<int>(gradient.at<uchar>(y, x)) - 127) * 2;
            dst.at<uchar>(y, x) = std::min(255, val);
        }
    }
}

// D. Sobel Y Filter (detects vertical edges)
void applySobelY(const cv::Mat& src, cv::Mat& dst) {
    // Convert to grayscale first if color image
    cv::Mat gray;
    if (src.channels() == 3) {
        applyGrayscale(src, gray);
    } else {
        gray = src.clone();
    }

    // Define Sobel Y kernel (detects horizontal edges)
    float sobelYData[9] = {
        -1, -2, -1,
         0,  0,  0,
         1,  2,  1
    };
    cv::Mat kernel(3, 3, CV_32F, sobelYData);

    // Apply convolution
    cv::Mat gradient;
    applyConvolution(gray, gradient, kernel);

    // Convert to absolute values and scale for visibility
    dst = cv::Mat::zeros(gradient.size(), CV_8UC1);
    for (int y = 0; y < gradient.rows; y++) {
        for (int x = 0; x < gradient.cols; x++) {
            // Get absolute value and scale
            int val = std::abs(static_cast<int>(gradient.at<uchar>(y, x)) - 127) * 2;
            dst.at<uchar>(y, x) = std::min(255, val);
        }
    }
}

// E. Edge Magnitude (combines Sobel X and Y)
// Formula: magnitude = sqrt(Gx² + Gy²)
void applyEdgeMagnitude(const cv::Mat& src, cv::Mat& dst) {
    // Convert to grayscale first if color image
    cv::Mat gray;
    if (src.channels() == 3) {
        applyGrayscale(src, gray);
    } else {
        gray = src.clone();
    }

    // Define kernels
    float sobelXData[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
    float sobelYData[9] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};

    cv::Mat kernelX(3, 3, CV_32F, sobelXData);
    cv::Mat kernelY(3, 3, CV_32F, sobelYData);

    // Apply convolutions
    cv::Mat gradX = cv::Mat::zeros(gray.size(), CV_32F);
    cv::Mat gradY = cv::Mat::zeros(gray.size(), CV_32F);

    // Manual convolution for precise control
    for (int y = 0; y < gray.rows; y++) {
        for (int x = 0; x < gray.cols; x++) {
            float sumX = 0.0, sumY = 0.0;

            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int srcY = y + ky;
                    int srcX = x + kx;

                    // Border handling
                    if (srcY < 0) srcY = -srcY;
                    if (srcY >= gray.rows) srcY = 2 * gray.rows - srcY - 2;
                    if (srcX < 0) srcX = -srcX;
                    if (srcX >= gray.cols) srcX = 2 * gray.cols - srcX - 2;

                    srcY = std::max(0, std::min(gray.rows - 1, srcY));
                    srcX = std::max(0, std::min(gray.cols - 1, srcX));

                    uchar pixelValue = gray.at<uchar>(srcY, srcX);
                    sumX += pixelValue * kernelX.at<float>(ky + 1, kx + 1);
                    sumY += pixelValue * kernelY.at<float>(ky + 1, kx + 1);
                }
            }

            gradX.at<float>(y, x) = sumX;
            gradY.at<float>(y, x) = sumY;
        }
    }

    // Calculate magnitude: sqrt(Gx² + Gy²)
    dst = cv::Mat::zeros(gray.size(), CV_8UC1);
    for (int y = 0; y < gray.rows; y++) {
        for (int x = 0; x < gray.cols; x++) {
            float gx = gradX.at<float>(y, x);
            float gy = gradY.at<float>(y, x);
            float magnitude = std::sqrt(gx * gx + gy * gy);

            // Normalize to 0-255 range
            dst.at<uchar>(y, x) = static_cast<uchar>(std::min(255.0f, magnitude));
        }
    }

    // Apply threshold for cleaner binary edge map
    int threshold = 50;
    for (int y = 0; y < dst.rows; y++) {
        for (int x = 0; x < dst.cols; x++) {
            if (dst.at<uchar>(y, x) < threshold) {
                dst.at<uchar>(y, x) = 0;
            } else {
                dst.at<uchar>(y, x) = 255;
            }
        }
    }
}

// F. Custom Creative Filter - Sepia Tone Effect
// This gives an old photograph/vintage look
void applyCustomFilter(const cv::Mat& src, cv::Mat& dst) {
    dst = cv::Mat::zeros(src.size(), src.type());

    for (int y = 0; y < src.rows; y++) {
        for (int x = 0; x < src.cols; x++) {
            cv::Vec3b pixel = src.at<cv::Vec3b>(y, x);
            uchar blue = pixel[0];
            uchar green = pixel[1];
            uchar red = pixel[2];

            // Sepia tone formula
            int sepiaRed = static_cast<int>(0.393 * red + 0.769 * green + 0.189 * blue);
            int sepiaGreen = static_cast<int>(0.349 * red + 0.686 * green + 0.168 * blue);
            int sepiaBlue = static_cast<int>(0.272 * red + 0.534 * green + 0.131 * blue);

            // Clamp values to [0, 255]
            dst.at<cv::Vec3b>(y, x)[0] = std::min(255, sepiaBlue);
            dst.at<cv::Vec3b>(y, x)[1] = std::min(255, sepiaGreen);
            dst.at<cv::Vec3b>(y, x)[2] = std::min(255, sepiaRed);
        }
    }
}
