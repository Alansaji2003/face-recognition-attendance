# Training and Utility Scripts

This directory contains essential scripts for training and preparing your face recognition system.

## 📋 Scripts Overview

### 1. train_model.cpp
**Purpose**: Train a face recognition model from your dataset
- Processes organized face images
- Creates LBPH face recognition model
- Generates labels mapping file
- Provides training statistics

### 2. resize_images.cpp
**Purpose**: Preprocess raw images for training
- Detects faces in photos
- Extracts and crops face regions
- Resizes to standard dimensions
- Applies image enhancements
- Creates data augmentation (optional)

### 3. build.sh / build.bat
**Purpose**: Build the entire project including training scripts
- Cross-platform build automation
- Dependency checking
- Compilation of all components

## 🚀 Quick Start Guide

### Step 1: Prepare Your Raw Images
```bash
# Organize your photos like this:
raw_photos/
├── john_doe/
│   ├── photo1.jpg
│   ├── photo2.jpg
│   └── photo3.jpg
├── jane_smith/
│   ├── img1.jpg
│   └── img2.jpg
└── ...
```

### Step 2: Build the Scripts
```bash
# Linux/macOS
./build.sh

# Windows
scripts\build.bat

# Or manually compile:
g++ -std=c++17 scripts/resize_images.cpp -o resize_images `pkg-config --cflags --libs opencv4`
g++ -std=c++17 scripts/train_model.cpp -o train_model `pkg-config --cflags --libs opencv4`
```

### Step 3: Preprocess Images
```bash
# Basic preprocessing
./resize_images raw_photos processed_dataset

# With options
./resize_images raw_photos processed_dataset --size 200x200 --augment 3 --enhance
```

### Step 4: Train the Model
```bash
./train_model processed_dataset models/face_model.xml models/labels.txt
```

## 📖 Detailed Usage

### resize_images
```bash
Usage: ./resize_images <input_dir> <output_dir> [options]

Options:
  --size WxH           Target face size (default: 200x200)
  --no-enhance         Disable image enhancement
  --augment N          Create N augmented versions per face
  --cascade PATH       Path to face cascade file

Example:
  ./resize_images ./photos ./dataset --size 200x200 --augment 3
```

**Features:**
- ✅ Automatic face detection and extraction
- ✅ Image quality enhancement (CLAHE, noise reduction)
- ✅ Data augmentation (rotation, brightness, flipping)
- ✅ Batch processing with progress tracking
- ✅ Error handling for corrupted images

### train_model
```bash
Usage: ./train_model <dataset_path> <model_output> <labels_output>

Parameters:
  dataset_path   Path to processed dataset directory
  model_output   Output path for trained model (.xml)
  labels_output  Output path for labels file (.txt)

Example:
  ./train_model ./dataset ./models/face_model.xml ./models/labels.txt
```

**Features:**
- ✅ LBPH (Local Binary Pattern Histogram) algorithm
- ✅ Automatic label generation
- ✅ Training progress and statistics
- ✅ Model validation and error checking
- ✅ Cross-platform compatibility

## 🔧 Configuration

### Image Processing Parameters
```cpp
// In resize_images.cpp
const Size FACE_SIZE(200, 200);  // Standard face size
const double SCALE_FACTOR = 1.1; // Face detection scale
const int MIN_NEIGHBORS = 5;     // Detection sensitivity
```

### Training Parameters
```cpp
// In train_model.cpp
const Size FACE_SIZE(200, 200);  // Must match preprocessing
const double SCALE_FACTOR = 1.1;
const int MIN_NEIGHBORS = 5;
```

## 📊 Expected Results

### Good Training Dataset
- **Images per person**: 20-50 recommended
- **Image quality**: Clear, well-lit faces
- **Variety**: Different angles, expressions, lighting
- **Resolution**: At least 200x200 pixels after processing

### Training Output
```
📊 Training Data Summary:
   Total images processed: 150
   Faces extracted: 142
   People: 5
   Success rate: 94.7%

🤖 Training face recognition model...
✓ Model trained and saved to: models/face_model.xml
✓ Labels saved to: models/labels.txt
```

## 🐛 Troubleshooting

### Common Issues

**"Could not load face cascade"**
```bash
# Download the cascade file:
wget https://raw.githubusercontent.com/opencv/opencv/master/data/haarcascades/haarcascade_frontalface_default.xml
# Place in models/ directory
```

**"No faces detected"**
- Check image quality and lighting
- Ensure faces are clearly visible
- Try adjusting detection parameters
- Verify image file formats (jpg, png, bmp)

**"Training failed"**
- Need at least 2 people with multiple images each
- Check that processed dataset has correct structure
- Verify OpenCV installation includes face module

**Low recognition accuracy**
- Collect more training images per person
- Improve image quality and variety
- Ensure consistent lighting conditions
- Remove incorrectly detected faces from dataset

## 🔒 Privacy and Security

### Important Reminders
- ❌ **Never commit personal training images to version control**
- ❌ **Never commit trained models with personal data**
- ✅ **Keep all personal data in private directories**
- ✅ **Use environment variables for private paths**
- ✅ **Follow data protection guidelines**

### Recommended Directory Structure
```bash
# Your workspace
/your-workspace/
├── face-recognition-attendance/     # Git repository (public)
│   ├── scripts/                     # Training scripts (safe)
│   └── src/                         # Source code (safe)
└── private-attendance-data/         # Private data (NEVER commit)
    ├── raw_photos/                  # Original photos
    ├── processed_dataset/           # Processed training data
    ├── models/                      # Trained models
    │   ├── face_model.xml
    │   └── labels.txt
    └── attendance_records/          # Real attendance data
```

## 📚 Additional Resources

- [OpenCV Face Recognition Tutorial](https://docs.opencv.org/master/da/d60/tutorial_face_main.html)
- [LBPH Algorithm Explanation](https://towardsdatascience.com/face-recognition-how-lbph-works-90ec258c3d6b)
- [Data Augmentation Techniques](https://machinelearningmastery.com/how-to-configure-image-data-augmentation-when-training-deep-learning-neural-networks/)
- [Face Detection Best Practices](https://learnopencv.com/face-detection-opencv-dlib-and-deep-learning-c-python/)

## 🤝 Contributing

When contributing training scripts:
- Test with sample datasets only
- Document all parameters and options
- Include error handling and validation
- Follow privacy guidelines
- Add comprehensive comments