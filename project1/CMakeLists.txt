cmake_minimum_required(VERSION 3.10)
project(VideoFilterApp)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenCV package
find_package(OpenCV REQUIRED)

# Include OpenCV headers
include_directories(${OpenCV_INCLUDE_DIRS})

# Add executable
add_executable(video_filter
    main.cpp
    filter2D.cpp
    filters.cpp
    imgDisplay.cpp
    video.cpp
)

# Link OpenCV libraries
target_link_libraries(video_filter ${OpenCV_LIBS})

# Print OpenCV version (helpful for debugging)
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
