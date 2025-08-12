# Model Files

This directory should contain the required model files for face detection and recognition.

## Required Files

⚠️ **PRIVACY WARNING**: This directory should contain ONLY public models. Never commit personal face models or real names!

### 1. haarcascade_frontalface_default.xml
- **Purpose**: Face detection using Haar cascades
- **Source**: OpenCV repository (public)
- **Download**: https://github.com/opencv/opencv/tree/master/data/haarcascades
- **Size**: ~930 KB
- **Status**: ✅ Safe to commit (public model)

### 2. face_model.xml
- **Purpose**: Face recognition using LBPH (Local Binary Pattern Histogram)
- **Source**: Train your own model with YOUR dataset
- **Note**: ❌ NEVER commit this file - contains biometric data
- **Location**: Keep in private directory outside repository

### 3. labels.txt
- **Purpose**: Maps face IDs to person names
- **Format**: 
  ```
  0 Demo_Person_1
  1 Sample_User_2
  2 Test_Subject_3
  ```
- **Note**: ❌ Use fake names only, keep real names private

## Training Your Own Model

To create your own face recognition model:

1. Collect face images for each person (20-50 images recommended)
2. Organize them in folders by person
3. Use the training script to generate `face_model.xml`
4. Create corresponding `labels.txt` file

## File Placement

After obtaining these files, place them in this `models/` directory:

```
models/
├── haarcascade_frontalface_default.xml
├── face_model.xml
├── labels.txt
└── README.md (this file)
```

## 🔒 CRITICAL Privacy Notes

- **❌ NEVER commit personal face models to version control**
- **❌ NEVER commit real training images**
- **❌ NEVER commit files with real names**
- **✅ Keep all personal data in separate private directories**
- **✅ Use environment variables for private data paths**
- **✅ Only commit public models and demo data**

## Recommended Setup

```bash
# Repository structure (safe to commit)
face-recognition-attendance/
├── models/
│   ├── haarcascade_frontalface_default.xml  # ✅ Public model
│   ├── labels.example.txt                   # ✅ Demo names
│   └── README.md

# Private data structure (NEVER commit)
/private/attendance-data/
├── models/
│   ├── face_model.xml                       # ❌ Personal model
│   └── labels.txt                           # ❌ Real names
├── dataset/                                 # ❌ Training images
└── attendance/                              # ❌ Real data
```

## Model Performance

- **Haar Cascade**: Fast detection, works well in good lighting
- **LBPH**: Good for face recognition, handles some lighting variations
- **Accuracy**: Depends on training data quality and quantity

For better performance, consider:
- Using more advanced models (DNN-based)
- Collecting diverse training images
- Proper lighting during training and recognition