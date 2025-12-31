#include "filter2D.h"
#include <iostream>

// Apply a 2D convolution to an image
// This is the CORE algorithm - understand this well!
void applyConvolution(const cv::Mat& src, cv::Mat& dst, const cv::Mat& kernel) {
    // Kernel must be square and odd-sized (3x3, 5x5, etc.)
    CV_Assert(kernel.rows == kernel.cols);
    CV_Assert(kernel.rows % 2 == 1);

    int kernelRadius = kernel.rows / 2;

    // Initialize output image with same size and type as input
    dst = cv::Mat::zeros(src.size(), src.type());

    // Convert kernel to float for calculations
    cv::Mat kernelFloat;
    kernel.convertTo(kernelFloat, CV_32F);

    // Process each pixel
    for (int y = 0; y < src.rows; y++) {
        for (int x = 0; x < src.cols; x++) {

            // For each color channel (BGR)
            for (int c = 0; c < src.channels(); c++) {
                float sum = 0.0;

                // Apply kernel
                for (int ky = -kernelRadius; ky <= kernelRadius; ky++) {
                    for (int kx = -kernelRadius; kx <= kernelRadius; kx++) {

                        // Calculate source pixel coordinates
                        int srcY = y + ky;
                        int srcX = x + kx;

                        // Border handling: reflection
                        // If we go outside the image, reflect back in
                        if (srcY < 0) srcY = -srcY;
                        if (srcY >= src.rows) srcY = 2 * src.rows - srcY - 2;
                        if (srcX < 0) srcX = -srcX;
                        if (srcX >= src.cols) srcX = 2 * src.cols - srcX - 2;

                        // Clamp to valid range (safety check)
                        srcY = std::max(0, std::min(src.rows - 1, srcY));
                        srcX = std::max(0, std::min(src.cols - 1, srcX));

                        // Get pixel value and kernel value
                        uchar pixelValue;
                        if (src.channels() == 1) {
                            pixelValue = src.at<uchar>(srcY, srcX);
                        } else {
                            pixelValue = src.at<cv::Vec3b>(srcY, srcX)[c];
                        }

                        float kernelValue = kernelFloat.at<float>(ky + kernelRadius, kx + kernelRadius);

                        // Accumulate
                        sum += pixelValue * kernelValue;
                    }
                }

                // Clamp result to valid range [0, 255]
                sum = std::max(0.0f, std::min(255.0f, sum));

                // Write to output
                if (dst.channels() == 1) {
                    dst.at<uchar>(y, x) = static_cast<uchar>(sum);
                } else {
                    dst.at<cv::Vec3b>(y, x)[c] = static_cast<uchar>(sum);
                }
            }
        }
    }
}
