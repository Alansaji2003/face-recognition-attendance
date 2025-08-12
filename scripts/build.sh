#!/bin/bash

# Face Recognition Attendance System Build Script
# This script builds both C++ and Java components

set -e  # Exit on any error

echo "🚀 Building Face Recognition Attendance System..."

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${GREEN}[INFO]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Check if OpenCV is installed
check_opencv() {
    print_status "Checking OpenCV installation..."
    
    if pkg-config --exists opencv4; then
        OPENCV_VERSION=$(pkg-config --modversion opencv4)
        print_status "Found OpenCV $OPENCV_VERSION"
        return 0
    elif pkg-config --exists opencv; then
        OPENCV_VERSION=$(pkg-config --modversion opencv)
        print_status "Found OpenCV $OPENCV_VERSION"
        return 0
    else
        print_error "OpenCV not found! Please install OpenCV with contrib modules."
        print_error "Ubuntu/Debian: sudo apt-get install libopencv-dev libopencv-contrib-dev"
        print_error "macOS: brew install opencv"
        return 1
    fi
}

# Check if Java is installed
check_java() {
    print_status "Checking Java installation..."
    
    if command -v javac &> /dev/null; then
        JAVA_VERSION=$(javac -version 2>&1 | cut -d' ' -f2)
        print_status "Found Java compiler $JAVA_VERSION"
        return 0
    else
        print_error "Java compiler (javac) not found! Please install JDK 8 or higher."
        return 1
    fi
}

# Create necessary directories
create_directories() {
    print_status "Creating directory structure..."
    
    mkdir -p build/bin
    mkdir -p data/screenshots
    mkdir -p reports
    mkdir -p models
    
    print_status "Directory structure created."
}

# Build C++ component
build_cpp() {
    print_status "Building C++ component..."
    
    if command -v cmake &> /dev/null; then
        # Use CMake if available
        print_status "Using CMake build system..."
        cd build
        cmake ..
        make -j$(nproc)
        cd ..
        print_status "C++ component built successfully with CMake."
    else
        # Fallback to direct compilation
        print_status "Using direct compilation (CMake not found)..."
        
        if [[ "$OSTYPE" == "linux-gnu"* ]]; then
            # Linux - compile main recognition system
            g++ -std=c++17 -O3 src/cpp/recognize.cpp \
                $(pkg-config --cflags --libs opencv4 || pkg-config --cflags --libs opencv) \
                -o build/bin/recognize
            
            # Compile training scripts
            g++ -std=c++17 -O3 scripts/train_model.cpp \
                $(pkg-config --cflags --libs opencv4 || pkg-config --cflags --libs opencv) \
                -o build/bin/train_model
            
            g++ -std=c++17 -O3 scripts/resize_images.cpp \
                $(pkg-config --cflags --libs opencv4 || pkg-config --cflags --libs opencv) \
                -o build/bin/resize_images
                
        elif [[ "$OSTYPE" == "darwin"* ]]; then
            # macOS - compile main recognition system
            clang++ -std=c++17 -O3 src/cpp/recognize.cpp \
                $(pkg-config --cflags --libs opencv4 || pkg-config --cflags --libs opencv) \
                -o build/bin/recognize
            
            # Compile training scripts
            clang++ -std=c++17 -O3 scripts/train_model.cpp \
                $(pkg-config --cflags --libs opencv4 || pkg-config --cflags --libs opencv) \
                -o build/bin/train_model
            
            clang++ -std=c++17 -O3 scripts/resize_images.cpp \
                $(pkg-config --cflags --libs opencv4 || pkg-config --cflags --libs opencv) \
                -o build/bin/resize_images
        else
            print_error "Unsupported OS for automatic compilation. Please use CMake or compile manually."
            return 1
        fi
        
        print_status "C++ component and training scripts built successfully."
    fi
}

# Build Java component
build_java() {
    print_status "Building Java component..."
    
    cd src/java
    javac -cp . AttendanceTakerUI.java
    cd ../..
    
    # Copy to build directory
    cp src/java/*.class build/bin/ 2>/dev/null || true
    
    print_status "Java component built successfully."
}

# Copy required files
copy_files() {
    print_status "Copying required files..."
    
    # Copy models if they exist
    if [ -d "models" ]; then
        cp models/* build/bin/ 2>/dev/null || print_warning "No model files found in models/ directory"
    fi
    
    # Create sample labels.txt if it doesn't exist
    if [ ! -f "build/bin/labels.txt" ]; then
        print_warning "Creating sample labels.txt file..."
        echo "0 John_Doe" > build/bin/labels.txt
        echo "1 Jane_Smith" >> build/bin/labels.txt
        print_warning "Please update build/bin/labels.txt with your actual face labels."
    fi
    
    print_status "Files copied successfully."
}

# Main build process
main() {
    print_status "Starting build process..."
    
    # Check dependencies
    if ! check_opencv; then
        exit 1
    fi
    
    if ! check_java; then
        exit 1
    fi
    
    # Build process
    create_directories
    build_cpp
    build_java
    copy_files
    
    print_status "✅ Build completed successfully!"
    echo ""
    print_status "To use the system:"
    print_status "  1. Preprocess images: ./build/bin/resize_images raw_photos processed_dataset"
    print_status "  2. Train model: ./build/bin/train_model processed_dataset models/face_model.xml models/labels.txt"
    print_status "  3. Run recognition: ./build/bin/recognize --standalone"
    print_status "  4. Or use Java GUI: cd build/bin && java AttendanceTakerUI"
    echo ""
    print_warning "Required files (download separately):"
    print_warning "  - haarcascade_frontalface_default.xml (from OpenCV repository)"
    print_warning "  - Your own training dataset (keep private!)"
}

# Run main function
main "$@"