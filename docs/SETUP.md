# Setup Guide

This guide will help you set up the Face Recognition Attendance System on your machine.

## 📋 Prerequisites

### System Requirements
- **OS**: Windows 10+, Ubuntu 18.04+, or macOS 10.14+
- **RAM**: 4GB minimum, 8GB recommended
- **Storage**: 2GB free space
- **Camera**: USB webcam or built-in camera

### Software Requirements
- **C++ Compiler**: 
  - Windows: Visual Studio 2019+ or Build Tools
  - Linux: GCC 7+ or Clang 6+
  - macOS: Xcode Command Line Tools
- **Java**: JDK 8 or higher
- **OpenCV**: 4.x with contrib modules
- **CMake**: 3.10+ (optional but recommended)

## 🛠️ Installation Steps

### 1. Install OpenCV

#### Windows
```bash
# Option 1: Download pre-built binaries
# Download from https://opencv.org/releases/
# Extract to C:\opencv\

# Option 2: Use vcpkg
vcpkg install opencv[contrib]:x64-windows
```

#### Ubuntu/Debian
```bash
sudo apt update
sudo apt install libopencv-dev libopencv-contrib-dev
```

#### macOS
```bash
brew install opencv
```

### 2. Install Java Development Kit
```bash
# Ubuntu/Debian
sudo apt install openjdk-11-jdk

# macOS
brew install openjdk@11

# Windows - Download from Oracle or use OpenJDK
```

### 3. Clone the Repository
```bash
git clone https://github.com/yourusername/face-recognition-attendance.git
cd face-recognition-attendance
```

### 4. Build the Project

#### Using Build Scripts (Recommended)
```bash
# Linux/macOS
chmod +x scripts/build.sh
./scripts/build.sh

# Windows
scripts\build.bat
```

#### Manual Build
```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
make -j4  # Linux/macOS
# or use Visual Studio on Windows
```

### 5. Prepare Model Files

⚠️ **PRIVACY WARNING**: Never commit personal face images or trained models to version control!

You need three essential files (keep these PRIVATE):

#### a) Face Detection Model
Download `haarcascade_frontalface_default.xml` from:
```
https://github.com/opencv/opencv/tree/master/data/haarcascades
```

#### b) Face Recognition Model
Train your own model or use a pre-trained one:
```python
# Example training script (create train_model.py)
import cv2
import numpy as np
import os

# Training code here...
```

#### c) Labels File
Create `labels.txt` with format (use fake names for demo):
```
0 Demo_Person_1
1 Demo_Person_2
2 Sample_User
```

**CRITICAL**: Keep all personal data in a separate directory outside the git repository!

#### Recommended Directory Structure
```bash
# Your actual setup should look like this:
/your-workspace/
├── face-recognition-attendance/     # Git repository (public code)
│   ├── src/
│   ├── docs/
│   └── README.md
└── attendance-private-data/         # Private data (NEVER commit)
    ├── models/
    │   ├── face_model.xml          # Your trained model
    │   └── labels.txt              # Real names
    ├── dataset/                    # Training images
    │   ├── person1/
    │   └── person2/
    └── attendance_records/         # Real attendance data
```

## 🔧 Configuration

### 1. Update File Paths
Edit the paths in both source files to match your setup:

**C++ (src/cpp/recognize.cpp):**
```cpp
const string BASE_PATH = "./";  // Adjust as needed
```

**Java (src/java/AttendanceTakerUI.java):**
```java
private final Path basePath = Paths.get(".");  // Adjust as needed
```

### 2. Camera Configuration
The system uses camera index 0 by default. If you have multiple cameras:
```cpp
VideoCapture cap(1);  // Try different indices: 0, 1, 2...
```

### 3. Recognition Parameters
Adjust these values in `recognize.cpp` for better accuracy:
```cpp
const int REQUIRED_CONSECUTIVE_FRAMES = 15;  // Frames to confirm presence
const double CONFIDENCE_THRESHOLD = 70.0;    // Recognition confidence
const string LATE_TIME_THRESHOLD = "09:00:00"; // Late arrival time
```

## 🧪 Testing the Installation

### 1. Test C++ Component
```bash
cd build/bin
./recognize --standalone

# You should see:
# - Camera feed window
# - Console output with system status
# - Face detection rectangles (if faces are detected)
```

### 2. Test Java GUI
```bash
cd build/bin
java AttendanceTakerUI

# You should see:
# - GUI window with camera feed area
# - Start/Stop buttons
# - Attendance list panel
```

### 3. Test Integration
1. Start the Java GUI
2. Click "Start Recognition"
3. Show your face to the camera
4. Check if attendance is recorded in both GUI and files

## 🐛 Troubleshooting

### Common Issues

#### "OpenCV not found"
```bash
# Linux: Check if opencv is installed
pkg-config --modversion opencv4

# Windows: Verify paths in build script
# macOS: Reinstall with brew
brew reinstall opencv
```

#### "Camera not detected"
```bash
# Check camera permissions
# Try different camera indices
# Verify camera is not used by another application
```

#### "Face not recognized"
```bash
# Check if face_model.xml exists and is valid
# Verify labels.txt format
# Ensure good lighting conditions
# Check confidence threshold settings
```

#### "Java compilation errors"
```bash
# Verify Java version
java -version
javac -version

# Check JAVA_HOME environment variable
echo $JAVA_HOME  # Linux/macOS
echo %JAVA_HOME% # Windows
```

### Performance Issues

#### Low FPS
- Reduce camera resolution
- Optimize face detection parameters
- Use release build instead of debug

#### High CPU usage
- Increase frame skip interval
- Reduce detection frequency
- Use hardware acceleration if available

#### Memory leaks
- Ensure proper OpenCV cleanup
- Check for unclosed file handles
- Monitor with tools like Valgrind (Linux) or Application Verifier (Windows)

## 📁 Directory Structure After Setup

```
face-recognition-attendance/
├── build/
│   └── bin/
│       ├── recognize(.exe)
│       ├── AttendanceTakerUI.class
│       ├── haarcascade_frontalface_default.xml
│       ├── face_model.xml
│       └── labels.txt
├── data/
│   ├── attendance.txt
│   ├── attendance.csv
│   └── screenshots/
├── reports/
│   └── daily_report_*.txt
└── current_frame.jpg
```

## 🔐 Security Considerations

### File Permissions
```bash
# Ensure proper permissions for data files
chmod 644 data/attendance.*
chmod 755 data/screenshots/
```

### Model Security
- Keep face models secure and private
- Don't commit personal face data to version control
- Use encrypted storage for sensitive attendance data

### Network Security
- If deploying on network, use HTTPS
- Implement proper authentication
- Sanitize all inputs

## 🚀 Next Steps

After successful setup:

1. **Train your face model** with actual faces
2. **Configure attendance rules** (late time, etc.)
3. **Set up automated backups** for attendance data
4. **Customize the GUI** for your organization
5. **Add additional features** as needed

## 📞 Getting Help

If you encounter issues:

1. Check the [Troubleshooting](#-troubleshooting) section
2. Search existing [GitHub Issues](https://github.com/yourusername/face-recognition-attendance/issues)
3. Create a new issue with:
   - Your OS and versions
   - Complete error messages
   - Steps to reproduce
   - Screenshots if applicable

## 📚 Additional Resources

- [OpenCV Documentation](https://docs.opencv.org/)
- [Java Swing Tutorial](https://docs.oracle.com/javase/tutorial/uiswing/)
- [CMake Documentation](https://cmake.org/documentation/)
- [Face Recognition Theory](https://en.wikipedia.org/wiki/Facial_recognition_system)