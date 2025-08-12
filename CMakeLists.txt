cmake_minimum_required(VERSION 3.10)
project(FaceRecognitionAttendance)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenCV
find_package(OpenCV REQUIRED)

# Include directories
include_directories(${OpenCV_INCLUDE_DIRS})

# Add executables
add_executable(recognize src/cpp/recognize.cpp)
add_executable(train_model scripts/train_model.cpp)
add_executable(resize_images scripts/resize_images.cpp)

# Link libraries
target_link_libraries(recognize ${OpenCV_LIBS})
target_link_libraries(train_model ${OpenCV_LIBS})
target_link_libraries(resize_images ${OpenCV_LIBS})

# Set output directory
set_target_properties(recognize train_model resize_images PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Copy required files to build directory
configure_file(${CMAKE_SOURCE_DIR}/models/haarcascade_frontalface_default.xml 
               ${CMAKE_BINARY_DIR}/bin/haarcascade_frontalface_default.xml COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/models/face_model.xml 
               ${CMAKE_BINARY_DIR}/bin/face_model.xml COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/models/labels.txt 
               ${CMAKE_BINARY_DIR}/bin/labels.txt COPYONLY)

# Create data directories
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/data)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/data/screenshots)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/bin/reports)

# Print OpenCV information
message(STATUS "OpenCV library status:")
message(STATUS "    version: ${OpenCV_VERSION}")
message(STATUS "    libraries: ${OpenCV_LIBS}")
message(STATUS "    include path: ${OpenCV_INCLUDE_DIRS}")

# Compiler-specific options
if(MSVC)
    target_compile_options(recognize PRIVATE /W4)
else()
    target_compile_options(recognize PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Debug/Release configurations
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")