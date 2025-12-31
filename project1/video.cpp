#include "video.h"
#include "filters.h"
#include <iostream>
#include <chrono>

// Apply filter based on key - OPTIMIZED FOR REAL-TIME VIDEO
void applyFilter(const cv::Mat& src, cv::Mat& dst, char filterKey) {
    switch(filterKey) {
        case 'g': // Grayscale - FAST (pixel-wise operation)
            applyGrayscale(src, dst);
            cv::cvtColor(dst, dst, cv::COLOR_GRAY2BGR);
            break;
        case 'b': { // Blur - OPTIMIZED (downscale first)
            // Downscale for speed
            cv::Mat small, blurred, resized;
            cv::resize(src, small, cv::Size(), 0.5, 0.5);
            applyGaussianBlur(small, blurred);
            cv::resize(blurred, dst, src.size());
            break;
        }
        case 'x': { // Sobel X - OPTIMIZED
            cv::Mat small, edges, resized;
            cv::resize(src, small, cv::Size(), 0.5, 0.5);
            applySobelX(small, edges);
            cv::resize(edges, resized, src.size());
            cv::cvtColor(resized, dst, cv::COLOR_GRAY2BGR);
            break;
        }
        case 'y': { // Sobel Y - OPTIMIZED
            cv::Mat small, edges, resized;
            cv::resize(src, small, cv::Size(), 0.5, 0.5);
            applySobelY(small, edges);
            cv::resize(edges, resized, src.size());
            cv::cvtColor(resized, dst, cv::COLOR_GRAY2BGR);
            break;
        }
        case 'e': { // Edge magnitude - OPTIMIZED
            cv::Mat small, edges, resized;
            cv::resize(src, small, cv::Size(), 0.5, 0.5);
            applyEdgeMagnitude(small, edges);
            cv::resize(edges, resized, src.size());
            cv::cvtColor(resized, dst, cv::COLOR_GRAY2BGR);
            break;
        }
        case 'c': // Sepia - FAST (pixel-wise operation)
            applyCustomFilter(src, dst);
            break;
        case 'o': // Original (no filter)
        default:
            dst = src.clone();
            break;
    }
}

// Apply multiple filters in sequence
void applyFilterChain(const cv::Mat& src, cv::Mat& dst, const std::vector<char>& chain) {
    if (chain.empty()) {
        dst = src.clone();
        return;
    }

    cv::Mat temp = src.clone();
    for (char filterKey : chain) {
        cv::Mat filtered;
        applyFilter(temp, filtered, filterKey);
        temp = filtered;
    }
    dst = temp;
}

// Calculate and display FPS
void displayFPS(cv::Mat& frame, double fps) {
    std::string fpsText = "FPS: " + std::to_string(static_cast<int>(fps));
    cv::putText(frame, fpsText, cv::Point(10, 30),
                cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(0, 255, 0), 2);
}

// Display current filter info
void displayFilterInfo(cv::Mat& frame, char currentFilter, const std::vector<char>& filterChain) {
    std::string filterName;
    switch(currentFilter) {
        case 'g': filterName = "Grayscale"; break;
        case 'b': filterName = "Gaussian Blur"; break;
        case 'x': filterName = "Sobel X"; break;
        case 'y': filterName = "Sobel Y"; break;
        case 'e': filterName = "Edge Magnitude"; break;
        case 'c': filterName = "Sepia Tone"; break;
        case 'o': filterName = "Original"; break;
        default: filterName = "None"; break;
    }

    cv::putText(frame, "Filter: " + filterName, cv::Point(10, 70),
                cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(255, 255, 0), 2);

    // Display filter chain if active
    if (!filterChain.empty()) {
        std::string chainText = "Chain: ";
        for (char f : filterChain) {
            chainText += f;
            chainText += " ";
        }
        cv::putText(frame, chainText, cv::Point(10, 110),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 100, 255), 2);
    }
}

// Face filter modes
enum FaceFilterMode {
    BLUR,       // Privacy blur
    PIXELATE,   // Retro/Minecraft style
    CARTOON,    // Cartoon/comic effect
    COLOR_SWAP, // Funky color changes
    SEPIA_FACE  // Vintage only on face
};

// Apply creative face filter - INSTAGRAM/SNAPCHAT STYLE
void applyFaceEffect(cv::Mat& frame, cv::CascadeClassifier& faceCascade, FaceFilterMode mode = BLUR) {
    std::vector<cv::Rect> faces;
    cv::Mat gray;

    // Downscale for faster detection
    cv::Mat smallFrame;
    double scale = 0.5;
    cv::resize(frame, smallFrame, cv::Size(), scale, scale);

    // Convert to grayscale for face detection
    cv::cvtColor(smallFrame, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);

    // Detect faces on smaller image
    faceCascade.detectMultiScale(gray, faces, 1.1, 3, 0, cv::Size(20, 20));

    // Apply effect to each detected face
    for (auto& face : faces) {
        // Scale face coordinates back to original size
        face.x = static_cast<int>(face.x / scale);
        face.y = static_cast<int>(face.y / scale);
        face.width = static_cast<int>(face.width / scale);
        face.height = static_cast<int>(face.height / scale);

        // Draw bounding box
        cv::rectangle(frame, face, cv::Scalar(0, 255, 0), 2);

        // Extract face ROI (Region of Interest)
        cv::Mat faceROI = frame(face);

        // Apply selected filter mode
        cv::Mat filteredFace;

        switch(mode) {
            case BLUR: {
                // Privacy blur
                cv::GaussianBlur(faceROI, filteredFace, cv::Size(21, 21), 0);
                break;
            }
            case PIXELATE: {
                // Pixelate effect (Minecraft style)
                int pixelSize = 20;
                cv::Mat small, big;
                cv::resize(faceROI, small, cv::Size(faceROI.cols / pixelSize, faceROI.rows / pixelSize), 0, 0, cv::INTER_LINEAR);
                cv::resize(small, filteredFace, faceROI.size(), 0, 0, cv::INTER_NEAREST);
                break;
            }
            case CARTOON: {
                // Cartoon effect (edges + color quantization)
                cv::Mat cartoon;

                // Bilateral filter for cartoon look
                cv::bilateralFilter(faceROI, cartoon, 9, 75, 75);

                // Edge detection
                cv::Mat grayFace, edges;
                cv::cvtColor(faceROI, grayFace, cv::COLOR_BGR2GRAY);
                cv::medianBlur(grayFace, grayFace, 7);
                cv::adaptiveThreshold(grayFace, edges, 255,
                                     cv::ADAPTIVE_THRESH_MEAN_C,
                                     cv::THRESH_BINARY, 9, 2);
                cv::cvtColor(edges, edges, cv::COLOR_GRAY2BGR);

                // Combine
                cv::bitwise_and(cartoon, edges, filteredFace);
                break;
            }
            case COLOR_SWAP: {
                // Funky color swap (swap RGB channels)
                filteredFace = faceROI.clone();
                for (int y = 0; y < filteredFace.rows; y++) {
                    for (int x = 0; x < filteredFace.cols; x++) {
                        cv::Vec3b& pixel = filteredFace.at<cv::Vec3b>(y, x);
                        uchar temp = pixel[0];
                        pixel[0] = pixel[2]; // B = R
                        pixel[1] = pixel[0]; // G = B
                        pixel[2] = pixel[1]; // R = G
                    }
                }
                break;
            }
            case SEPIA_FACE: {
                // Sepia tone only on face
                filteredFace = cv::Mat::zeros(faceROI.size(), faceROI.type());
                for (int y = 0; y < faceROI.rows; y++) {
                    for (int x = 0; x < faceROI.cols; x++) {
                        cv::Vec3b pixel = faceROI.at<cv::Vec3b>(y, x);
                        int sepiaR = std::min(255, static_cast<int>(0.393 * pixel[2] + 0.769 * pixel[1] + 0.189 * pixel[0]));
                        int sepiaG = std::min(255, static_cast<int>(0.349 * pixel[2] + 0.686 * pixel[1] + 0.168 * pixel[0]));
                        int sepiaB = std::min(255, static_cast<int>(0.272 * pixel[2] + 0.534 * pixel[1] + 0.131 * pixel[0]));
                        filteredFace.at<cv::Vec3b>(y, x) = cv::Vec3b(sepiaB, sepiaG, sepiaR);
                    }
                }
                break;
            }
        }

        // Copy filtered face back to frame
        filteredFace.copyTo(faceROI);

        // Add filter mode label
        std::string filterName;
        switch(mode) {
            case BLUR: filterName = "Blur"; break;
            case PIXELATE: filterName = "Pixelate"; break;
            case CARTOON: filterName = "Cartoon"; break;
            case COLOR_SWAP: filterName = "Color Swap"; break;
            case SEPIA_FACE: filterName = "Sepia"; break;
        }

        cv::putText(frame, filterName, cv::Point(face.x, face.y - 10),
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 0), 2);
    }
}

// Main video processing function
void processVideo() {
    std::cout << "\n=== Real-Time Video Processing ===" << std::endl;
    std::cout << "Initializing webcam..." << std::endl;

    // Open webcam
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "ERROR: Could not open webcam!" << std::endl;
        std::cerr << "Make sure your webcam is connected and not being used by another application." << std::endl;
        return;
    }

    // Set camera resolution for better performance
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 640);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);

    std::cout << "✓ Webcam opened successfully!" << std::endl;
    std::cout << "  Resolution: 640x480 (optimized for performance)" << std::endl;
    std::cout << "\n=== Keyboard Controls ===" << std::endl;
    std::cout << "Filters (auto-chain when pressed):" << std::endl;
    std::cout << "  g - Add Grayscale to chain" << std::endl;
    std::cout << "  b - Add Gaussian Blur to chain" << std::endl;
    std::cout << "  x - Add Sobel X to chain" << std::endl;
    std::cout << "  y - Add Sobel Y to chain" << std::endl;
    std::cout << "  e - Add Edge Magnitude to chain" << std::endl;
    std::cout << "  c - Add Sepia Tone to chain" << std::endl;
    std::cout << "  o - Add Original to chain" << std::endl;
    std::cout << "\nChain Management:" << std::endl;
    std::cout << "  r - Clear chain (start over)" << std::endl;
    std::cout << "  1-9 - Save current chain to slot" << std::endl;
    std::cout << "  Shift+1-9 - Load chain from slot (!,@,#,$,%,^,&,*,()" << std::endl;
    std::cout << "\nFace Filters:" << std::endl;
    std::cout << "  f - Toggle face detection" << std::endl;
    std::cout << "  n - Next face filter mode (Blur→Pixelate→Cartoon→ColorSwap→Sepia)" << std::endl;
    std::cout << "\nOther:" << std::endl;
    std::cout << "  s - Save current frame" << std::endl;
    std::cout << "  q - Quit" << std::endl;
    std::cout << "\nStarting video stream..." << std::endl;
    std::cout << "TIP: Press 'r' first, then build your chain (e.g., b, g, e)\n" << std::endl;

    char currentFilter = 'o'; // Start with original
    bool faceDetectionEnabled = false;
    FaceFilterMode currentFaceMode = BLUR; // Start with blur mode
    std::vector<char> currentChain;
    std::map<int, std::vector<char>> savedChains; // Saved filter chains

    // Load Haar Cascade for face detection
    cv::CascadeClassifier faceCascade;
    std::string cascadePath = "/opt/homebrew/share/opencv4/haarcascades/haarcascade_frontalface_default.xml";
    if (!faceCascade.load(cascadePath)) {
        std::cout << "Warning: Could not load face cascade. Face detection will be disabled." << std::endl;
        std::cout << "Looking for: " << cascadePath << std::endl;
    }

    cv::Mat frame, processedFrame;
    int frameCount = 0;
    auto startTime = std::chrono::high_resolution_clock::now();

    while (true) {
        // Capture frame
        cap >> frame;
        if (frame.empty()) {
            std::cerr << "ERROR: Empty frame captured!" << std::endl;
            break;
        }

        // Apply current filter
        if (currentChain.empty()) {
            applyFilter(frame, processedFrame, currentFilter);
        } else {
            applyFilterChain(frame, processedFrame, currentChain);
        }

        // Apply face detection if enabled
        if (faceDetectionEnabled && !faceCascade.empty()) {
            applyFaceEffect(processedFrame, faceCascade, currentFaceMode);
        }

        // Calculate FPS
        frameCount++;
        auto currentTime = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double>(currentTime - startTime).count();
        double fps = frameCount / elapsed;

        // Display FPS and filter info
        displayFPS(processedFrame, fps);
        displayFilterInfo(processedFrame, currentFilter, currentChain);

        // Display face detection status
        if (faceDetectionEnabled) {
            std::string modeText;
            switch(currentFaceMode) {
                case BLUR: modeText = "Face Mode: Blur"; break;
                case PIXELATE: modeText = "Face Mode: Pixelate"; break;
                case CARTOON: modeText = "Face Mode: Cartoon"; break;
                case COLOR_SWAP: modeText = "Face Mode: Color Swap"; break;
                case SEPIA_FACE: modeText = "Face Mode: Sepia"; break;
            }
            cv::putText(processedFrame, "Face Detection: ON", cv::Point(10, frame.rows - 50),
                        cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);
            cv::putText(processedFrame, modeText, cv::Point(10, frame.rows - 20),
                        cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 150, 0), 2);
        }

        // Show frame
        cv::imshow("Video Filter - Press 'q' to quit", processedFrame);

        // Handle keyboard input
        int keyInt = cv::waitKey(1);
        char key = static_cast<char>(keyInt & 0xFF); // Ensure we get the ASCII character

        if (key == 'q') {
            std::cout << "Quitting..." << std::endl;
            break;
        } else if (key == 'g' || key == 'b' || key == 'x' || key == 'y' ||
                   key == 'e' || key == 'c' || key == 'o') {
            // DIRECTLY ADD TO CHAIN (don't clear!)
            currentFilter = key;
            currentChain.push_back(key);
            std::cout << "Added '" << key << "' to chain. Chain: ";
            for (char f : currentChain) std::cout << f << " ";
            std::cout << std::endl;
        } else if (key == 'r') {
            // Reset/clear chain
            currentChain.clear();
            std::cout << "Chain cleared!" << std::endl;
        } else if (key == 'f') {
            faceDetectionEnabled = !faceDetectionEnabled;
            std::cout << "Face detection: " << (faceDetectionEnabled ? "ON" : "OFF") << std::endl;
        } else if (key == 'n') {
            // Cycle through face filter modes
            currentFaceMode = static_cast<FaceFilterMode>((currentFaceMode + 1) % 5);
            std::string modeName;
            switch(currentFaceMode) {
                case BLUR: modeName = "Blur"; break;
                case PIXELATE: modeName = "Pixelate"; break;
                case CARTOON: modeName = "Cartoon"; break;
                case COLOR_SWAP: modeName = "Color Swap"; break;
                case SEPIA_FACE: modeName = "Sepia"; break;
            }
            std::cout << "Face filter mode: " << modeName << std::endl;
        } else if (key >= '1' && key <= '9') {
            // Save current filter/chain to slot
            int slot = key - '0';
            std::vector<char> toSave = currentChain.empty() ?
                                        std::vector<char>{currentFilter} : currentChain;
            savedChains[slot] = toSave;
            std::cout << "Saved to slot " << slot << ": ";
            for (char f : toSave) std::cout << f << " ";
            std::cout << std::endl;
        } else if (key == '!' || key == '@' || key == '#' || key == '$' ||
                   key == '%' || key == '^' || key == '&' || key == '*' || key == '(') {
            // Load chain from slot (Shift+1 through Shift+9)
            int slot = 0;
            if (key == '!') slot = 1;
            else if (key == '@') slot = 2;
            else if (key == '#') slot = 3;
            else if (key == '$') slot = 4;
            else if (key == '%') slot = 5;
            else if (key == '^') slot = 6;
            else if (key == '&') slot = 7;
            else if (key == '*') slot = 8;
            else if (key == '(') slot = 9;

            if (savedChains.find(slot) != savedChains.end()) {
                currentChain = savedChains[slot];
                if (!currentChain.empty()) {
                    currentFilter = currentChain.back();
                }
                std::cout << "Loaded slot " << slot << ": ";
                for (char f : currentChain) std::cout << f << " ";
                std::cout << std::endl;
            } else {
                std::cout << "Slot " << slot << " is empty!" << std::endl;
            }
        } else if (key == 's') {
            // Save current frame
            std::string filename = "video_capture_" + std::to_string(frameCount) + ".jpg";
            cv::imwrite(filename, processedFrame);
            std::cout << "Frame saved: " << filename << std::endl;
        }
    }

    cap.release();
    cv::destroyAllWindows();

    // Display final statistics
    auto endTime = std::chrono::high_resolution_clock::now();
    double totalTime = std::chrono::duration<double>(endTime - startTime).count();
    double avgFPS = frameCount / totalTime;

    std::cout << "\n=== Session Statistics ===" << std::endl;
    std::cout << "Total frames: " << frameCount << std::endl;
    std::cout << "Total time: " << totalTime << " seconds" << std::endl;
    std::cout << "Average FPS: " << avgFPS << std::endl;
}
