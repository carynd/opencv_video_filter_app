Project 1: Real-Time Video Filtering & Creative Effects
Overview
Build a real-time video processing application that applies various filters and effects to webcam input. You'll implement core filtering algorithms from scratch and combine them creatively to make fun visual effects on live video.
Project Requirements
Core Requirements (Must Complete All)
Requirement 1: Basic Image I/O and Display (10 points)

Load at least 3 static images from disk
Display them in separate windows
Implement proper window management and keyboard controls
Save processed images to disk

Requirement 2: Custom Filter Implementation (40 points)
Implement these filters from scratch (no cv::GaussianBlur(), cv::Sobel(), etc.):
A. Grayscale Conversion (5 pts)

Manual BGR to grayscale using: Gray = 0.299*R + 0.587*G + 0.114\*B
Apply to both static images and video

B. 5×5 Gaussian Blur (10 pts)

Implement 2D convolution manually
Use the Gaussian kernel:

1/256 \* [1 4 6 4 1]
[4 16 24 16 4]
[6 24 36 24 6]
[4 16 24 16 4]
[1 4 6 4 1]

Handle border pixels using reflection or replication

C. Sobel X and Sobel Y Filters (10 pts)

Implement both directional gradients:

Sobel X: Sobel Y:
[-1 0 1] [-1 -2 -1]
[-2 0 2] [ 0 0 0]
[-1 0 1] [ 1 2 1]

Compute gradient magnitude: magnitude = sqrt(Gx² + Gy²)
Create binary edge map with thresholding

D. Custom Creative Filter (15 pts)
Design and implement ONE original filter. Ideas:

Sepia tone effect
Cartoon effect (edges + color quantization)
Vignette effect
Color channel manipulation
Motion blur
Sharpening filter
Your own creative idea!

Requirement 3: Real-Time Video Processing (25 points)
Create an interactive application that:

Captures live video from webcam
Displays FPS in corner of frame
Applies filters based on keyboard input:

g - Grayscale
b - Blur
x - Sobel X
y - Sobel Y
e - Edge magnitude
c - Your custom filter
o - Original (no filter)
s - Save current frame
q - Quit

Runs at reasonable framerate (aim for 15+ fps)

Requirement 4: Filter Chaining (10 points)
Allow multiple filters to be applied in sequence:

Example: Blur → Grayscale → Edge detection
Press 1-9 to save current filter chain to that slot
Press F1-F9 to recall saved filter chains
Display current active filters on screen

Requirement 5: Face Detection + Filter (15 points)

Use OpenCV's pre-trained Haar Cascade face detector (cv::CascadeClassifier)
Detect faces in real-time video
Apply a special effect ONLY to detected face regions:

Option A: Blur/pixelate faces
Option B: Different color filter on faces
Option C: Edge detection on faces only
Option D: Your creative idea

Draw bounding box around detected faces

Code Structure Requirements
Required Files:
project1/
├── main.cpp # Main application loop
├── filter2D.cpp/h # Your 2D convolution implementation
├── filters.cpp/h # All filter implementations
├── imgDisplay.cpp/h # Image I/O and display functions
├── video.cpp/h # Video capture and processing
├── README.md # How to build and run
├── CMakeLists.txt or Makefile
└── test_images/ # At least 3 test images
├── image1.jpg
├── image2.jpg
└── image3.jpg
Code Quality Requirements:

✅ Clear function names and organization
✅ Comments explaining complex operations
✅ No memory leaks (check with valgrind or similar)
✅ Proper error handling (check if camera opened, images loaded, etc.)
✅ Modular design - filters should be separate, reusable functions

Deliverables

1. Source Code (50% of grade)
   All files listed above, properly organized
2. Demo Video (20% of grade)
   2-3 minute video showing:

All filters working on static images
Real-time video with different filter effects
Filter chaining in action
Face detection with effects
Smooth performance (show FPS)

3. Written Report (20% of grade)
   PDF document (4-6 pages) including:
   Section 1: Implementation Details

How you implemented each filter (algorithm description)
Any optimizations you made
Challenges you faced and solutions

Section 2: Results

Side-by-side comparisons of filters on test images
Performance analysis (FPS with different filters)
Screenshots from video demo

Section 3: Creative Filter

Detailed explanation of your custom filter
Why you chose it
Math/algorithm behind it
Examples showing it working

Section 4: Reflection

What you learned
What was most challenging
Ideas for future improvements

4. Build Instructions (10% of grade)
   Clear README.md with:

System requirements (OS, OpenCV version)
How to compile (exact commands)
How to run the program
Keyboard controls reference
Where to find test images

Grading Rubric (100 points)
ComponentPointsCriteriaFilters40All 4 filters implemented correctly, from scratchReal-time Video25Smooth performance, all controls work, FPS displayedFilter Chaining10Can combine filters, save/load chainsFace Detection15Detects faces, applies effect correctlyCode Quality20Clean, modular, well-commented, no memory issuesDemo Video20Clear demonstration of all featuresReport20Complete, clear explanations, good resultsBuild Instructions10Anyone can compile and run following READMECreativity Bonus+10Exceptional custom filter or extra features
Total: 100 points (+10 bonus possible)

Helpful Code Snippets
Loading Haar Cascade for Face Detection:
cppcv::CascadeClassifier face_cascade;
if(!face_cascade.load("haarcascade_frontalface_default.xml")) {
std::cout << "Error loading face cascade\n";
return -1;
}
Basic Video Capture Loop Structure:
cppcv::VideoCapture cap(0);
if(!cap.isOpened()) return -1;

cv::Mat frame;
while(true) {
cap >> frame;
if(frame.empty()) break;

    // Apply filters here

    cv::imshow("Video", frame);
    char key = cv::waitKey(1);
    if(key == 'q') break;

}
