# Computer Vision Project 1: Real-Time Video Filtering

A real-time video processing application that applies various filters and effects to webcam input and static images.

## Prerequisites

- **C++ Compiler** (g++, clang, or MSVC)
- **CMake** (version 3.10 or higher)
- **OpenCV** (version 4.x recommended)

## Installing OpenCV

### macOS

```bash
brew install opencv
```

### Ubuntu/Linux

```bash
sudo apt-get update
sudo apt-get install libopencv-dev
```

### Windows

Download from [OpenCV official website](https://opencv.org/releases/) and follow installation instructions.

## Project Structure

```
project1/
├── main.cpp              # Main application
├── filter2D.cpp/h        # 2D convolution implementation
├── filters.cpp/h         # All filter implementations
├── imgDisplay.cpp/h      # Image I/O and display
├── video.cpp/h           # Video capture and processing
├── CMakeLists.txt        # Build configuration
├── README.md             # This file
└── test_images/          # Test images folder
    ├── image1.jpeg
    ├── image2.jpeg
    └── image3.jpeg
```

## Setup Instructions

### Step 1: Add Test Images

Before building, add at least 3 test images to the `test_images/` folder:

```bash
cd project1
# Copy your images into test_images/ and name them:
# - image1.jpeg (or .jpg, .png)
# - image2.jpeg (or .jpg, .png)
# - image3.jpeg (or .jpg, .png)
```

**Supported formats**: JPEG (.jpeg, .jpg), PNG (.png), BMP (.bmp), TIFF (.tiff), and more!

OpenCV's `imread()` function automatically detects the format, so you can use any common image format.

### Step 2: Build the Project

```bash
# Navigate to project directory
cd project1

# Create build directory
mkdir build
cd build

# Run CMake
cmake ..

# Compile
make

# Or use cmake --build . for cross-platform compatibility
cmake --build .
```

### Step 3: Run the Application

```bash
# From the build directory
./video_filter
```

Or if you're still in the project root:

```bash
./build/video_filter
```

## Current Features (Phase 1)

✓ **Basic Image I/O**

- Load 3 static images from disk
- Display them in separate windows
- Save processed images

✓ **Grayscale Filter**

- Manual BGR to grayscale conversion
- Formula: Gray = 0.299*R + 0.587*G + 0.114\*B

✓ **2D Convolution Engine**

- Core algorithm for applying kernels
- Border handling using reflection

## Completed Features ✅

**All Core Filters:**
- ✅ Gaussian Blur (5×5 kernel)
- ✅ Sobel X & Y Edge Detection
- ✅ Edge Magnitude (sqrt(Gx² + Gy²))
- ✅ Custom Sepia Tone Filter

**Real-time Video:**
- ✅ Webcam capture (640×480, optimized)
- ✅ FPS counter display
- ✅ All keyboard controls working

**Advanced Features:**
- ✅ Filter Chaining (combine multiple filters)
- ✅ Save/Load chain presets (9 slots)
- ✅ Face Detection (Haar Cascade)
- ✅ Instagram/Snapchat-Style Face Filters:
  - Blur (privacy mode)
  - Pixelate (retro/Minecraft effect)
  - Cartoon (comic book style)
  - Color Swap (psychedelic colors)
  - Sepia Face (vintage look)

## Keyboard Controls

**Filters:**
- `g` - Grayscale
- `b` - Gaussian Blur
- `x` - Sobel X (vertical edges)
- `y` - Sobel Y (horizontal edges)
- `e` - Edge Magnitude
- `c` - Sepia Tone (custom filter)
- `o` - Original (no filter)

**Chain Management:**
- `r` - Reset/clear chain
- `1-9` - Save current chain to slot
- `Shift+1-9` - Load chain from slot

**Face Filters:**
- `f` - Toggle face detection ON/OFF
- `n` - Cycle through face filter modes:
  - Blur → Pixelate → Cartoon → Color Swap → Sepia

**Other:**
- `s` - Save current frame
- `q` - Quit

## Troubleshooting

### "Could not load images" Error

Make sure you have 3 images in the `test_images/` folder with the exact names:

- `test_images/image1.jpeg` (or .jpg, .png)
- `test_images/image2.jpeg` (or .jpg, .png)
- `test_images/image3.jpeg` (or .jpg, .png)

**Note**: The code expects `.jpeg` extension by default, but OpenCV supports all common formats.

### OpenCV Not Found

If CMake can't find OpenCV:

```bash
# macOS
export OpenCV_DIR=/opt/homebrew/opt/opencv

# Linux - find where OpenCV is installed
find /usr -name "OpenCVConfig.cmake"
```

### Build Errors

Make sure you have C++11 support:

```bash
g++ --version  # Should be 4.8 or higher
```

## Testing Your Setup

After building, run the program. You should see:

1. Console output showing images being loaded
2. Three windows displaying your original images
3. Three windows displaying grayscale versions
4. Three output files (`output_gray_1.jpg`, etc.) saved to disk

Press any key to close windows and proceed to the next step.

## Next Development Steps

1. **Implement Gaussian Blur**: Add the 5×5 Gaussian kernel filter
2. **Implement Sobel Filters**: Add edge detection (X, Y, magnitude)
3. **Add Custom Filter**: Implement creative sepia tone effect
4. **Video Capture**: Enable webcam processing
5. **Real-time Filtering**: Apply filters to live video with keyboard controls
6. **Filter Chaining**: Allow multiple filters in sequence
7. **Face Detection**: Use Haar Cascade for face detection and effects

## Learning Resources

- **2D Convolution**: Understanding how kernels slide over images
- **OpenCV Mat Class**: How images are stored as matrices
- **BGR vs RGB**: OpenCV uses BGR color order by default
- **Border Handling**: Techniques for pixels at image edges

## Author

Computer Vision Assignment - Building filters from scratch!
