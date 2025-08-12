/**
 * Face Recognition Model Training Script
 * 
 * This script trains a face recognition model using LBPH (Local Binary Pattern Histogram)
 * algorithm from OpenCV. It processes a dataset of face images organized in folders
 * by person and creates a trained model file.
 * 
 * Usage:
 *   ./train_model <dataset_path> <output_model_path> <output_labels_path>
 * 
 * Dataset Structure:
 *   dataset/
 *   ├── person1/
 *   │   ├── img1.jpg
 *   │   ├── img2.jpg
 *   │   └── ...
 *   ├── person2/
 *   │   ├── img1.jpg
 *   │   └── ...
 *   └── ...
 * 
 * @author Alan Saji
 * @version 1.0
 */

#include <opencv2/opencv.hpp>
#include <opencv2/face.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <map>

using namespace cv;
using namespace cv::face;
using namespace std;
namespace fs = std::filesystem;

// Configuration
const Size FACE_SIZE(200, 200);  // Standardized face size
const double SCALE_FACTOR = 1.1;
const int MIN_NEIGHBORS = 5;

/**
 * Load face detector
 */
bool loadFaceDetector(CascadeClassifier& face_cascade) {
    // Try multiple possible locations for the cascade file
    vector<string> cascade_paths = {
        "models/haarcascade_frontalface_default.xml",
        "haarcascade_frontalface_default.xml",
        "/usr/share/opencv4/haarcascades/haarcascade_frontalface_default.xml",
        "/usr/local/share/opencv4/haarcascades/haarcascade_frontalface_default.xml"
    };
    
    for (const string& path : cascade_paths) {
        if (face_cascade.load(path)) {
            cout << "✓ Loaded face cascade from: " << path << endl;
            return true;
        }
    }
    
    cerr << "❌ Error: Could not load face cascade classifier!" << endl;
    cerr << "Please ensure haarcascade_frontalface_default.xml is available." << endl;
    return false;
}

/**
 * Detect and extract face from image
 */
bool extractFace(const Mat& image, const CascadeClassifier& face_cascade, Mat& face) {
    Mat gray;
    cvtColor(image, gray, COLOR_BGR2GRAY);
    
    vector<Rect> faces;
    face_cascade.detectMultiScale(gray, faces, SCALE_FACTOR, MIN_NEIGHBORS);
    
    if (faces.empty()) {
        return false;
    }
    
    // Use the largest face detected
    Rect largest_face = faces[0];
    for (const Rect& face_rect : faces) {
        if (face_rect.area() > largest_face.area()) {
            largest_face = face_rect;
        }
    }
    
    // Extract and resize face
    Mat face_roi = gray(largest_face);
    resize(face_roi, face, FACE_SIZE);
    
    return true;
}

/**
 * Load training data from dataset directory
 */
bool loadTrainingData(const string& dataset_path, const CascadeClassifier& face_cascade,
                     vector<Mat>& faces, vector<int>& labels, map<int, string>& label_names) {
    
    if (!fs::exists(dataset_path)) {
        cerr << "❌ Error: Dataset path does not exist: " << dataset_path << endl;
        return false;
    }
    
    int label_id = 0;
    int total_images = 0;
    int processed_images = 0;
    
    cout << "\n📁 Processing dataset: " << dataset_path << endl;
    
    // Iterate through person directories
    for (const auto& person_dir : fs::directory_iterator(dataset_path)) {
        if (!person_dir.is_directory()) continue;
        
        string person_name = person_dir.path().filename().string();
        label_names[label_id] = person_name;
        
        cout << "👤 Processing person: " << person_name << " (ID: " << label_id << ")" << endl;
        
        int person_images = 0;
        
        // Process images for this person
        for (const auto& image_file : fs::directory_iterator(person_dir.path())) {
            if (!image_file.is_regular_file()) continue;
            
            string extension = image_file.path().extension().string();
            transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
            
            // Check if it's an image file
            if (extension != ".jpg" && extension != ".jpeg" && 
                extension != ".png" && extension != ".bmp") {
                continue;
            }
            
            total_images++;
            
            // Load image
            Mat image = imread(image_file.path().string());
            if (image.empty()) {
                cerr << "⚠️  Warning: Could not load image: " << image_file.path() << endl;
                continue;
            }
            
            // Extract face
            Mat face;
            if (extractFace(image, face_cascade, face)) {
                faces.push_back(face);
                labels.push_back(label_id);
                processed_images++;
                person_images++;
                
                if (processed_images % 10 == 0) {
                    cout << "   Processed " << processed_images << "/" << total_images << " images..." << endl;
                }
            } else {
                cerr << "⚠️  Warning: No face detected in: " << image_file.path() << endl;
            }
        }
        
        cout << "   ✓ " << person_images << " faces extracted for " << person_name << endl;
        label_id++;
    }
    
    cout << "\n📊 Training Data Summary:" << endl;
    cout << "   Total images processed: " << total_images << endl;
    cout << "   Faces extracted: " << processed_images << endl;
    cout << "   People: " << label_names.size() << endl;
    cout << "   Success rate: " << (processed_images * 100.0 / total_images) << "%" << endl;
    
    return !faces.empty();
}

/**
 * Train the face recognition model
 */
bool trainModel(const vector<Mat>& faces, const vector<int>& labels, 
               const string& model_path) {
    
    cout << "\n🤖 Training face recognition model..." << endl;
    
    // Create LBPH face recognizer
    Ptr<LBPHFaceRecognizer> recognizer = LBPHFaceRecognizer::create();
    
    try {
        // Train the model
        recognizer->train(faces, labels);
        
        // Save the model
        recognizer->save(model_path);
        
        cout << "✓ Model trained and saved to: " << model_path << endl;
        return true;
        
    } catch (const cv::Exception& ex) {
        cerr << "❌ Error training model: " << ex.what() << endl;
        return false;
    }
}

/**
 * Save label mappings to file
 */
bool saveLabels(const map<int, string>& label_names, const string& labels_path) {
    ofstream labels_file(labels_path);
    if (!labels_file.is_open()) {
        cerr << "❌ Error: Could not create labels file: " << labels_path << endl;
        return false;
    }
    
    for (const auto& pair : label_names) {
        labels_file << pair.first << " " << pair.second << endl;
    }
    
    labels_file.close();
    cout << "✓ Labels saved to: " << labels_path << endl;
    return true;
}

/**
 * Display usage information
 */
void showUsage(const string& program_name) {
    cout << "Face Recognition Model Training Script" << endl;
    cout << "=====================================" << endl;
    cout << endl;
    cout << "Usage:" << endl;
    cout << "  " << program_name << " <dataset_path> <model_output> <labels_output>" << endl;
    cout << endl;
    cout << "Parameters:" << endl;
    cout << "  dataset_path   : Path to training dataset directory" << endl;
    cout << "  model_output   : Output path for trained model (.xml)" << endl;
    cout << "  labels_output  : Output path for labels file (.txt)" << endl;
    cout << endl;
    cout << "Dataset Structure:" << endl;
    cout << "  dataset/" << endl;
    cout << "  ├── person1/" << endl;
    cout << "  │   ├── img1.jpg" << endl;
    cout << "  │   ├── img2.jpg" << endl;
    cout << "  │   └── ..." << endl;
    cout << "  ├── person2/" << endl;
    cout << "  │   └── ..." << endl;
    cout << "  └── ..." << endl;
    cout << endl;
    cout << "Example:" << endl;
    cout << "  " << program_name << " ./dataset ./models/face_model.xml ./models/labels.txt" << endl;
}

int main(int argc, char* argv[]) {
    cout << "🎯 Face Recognition Model Training Script" << endl;
    cout << "=========================================" << endl;
    
    // Check command line arguments
    if (argc != 4) {
        showUsage(argv[0]);
        return -1;
    }
    
    string dataset_path = argv[1];
    string model_path = argv[2];
    string labels_path = argv[3];
    
    cout << "📋 Configuration:" << endl;
    cout << "   Dataset: " << dataset_path << endl;
    cout << "   Model output: " << model_path << endl;
    cout << "   Labels output: " << labels_path << endl;
    
    // Load face detector
    CascadeClassifier face_cascade;
    if (!loadFaceDetector(face_cascade)) {
        return -1;
    }
    
    // Load training data
    vector<Mat> faces;
    vector<int> labels;
    map<int, string> label_names;
    
    if (!loadTrainingData(dataset_path, face_cascade, faces, labels, label_names)) {
        cerr << "❌ Error: Failed to load training data!" << endl;
        return -1;
    }
    
    if (faces.size() < 2) {
        cerr << "❌ Error: Need at least 2 face images to train the model!" << endl;
        return -1;
    }
    
    // Train the model
    if (!trainModel(faces, labels, model_path)) {
        return -1;
    }
    
    // Save labels
    if (!saveLabels(label_names, labels_path)) {
        return -1;
    }
    
    cout << "\n🎉 Training completed successfully!" << endl;
    cout << "📁 Files created:" << endl;
    cout << "   Model: " << model_path << endl;
    cout << "   Labels: " << labels_path << endl;
    cout << "\n💡 Next steps:" << endl;
    cout << "   1. Test the model with the recognition system" << endl;
    cout << "   2. Collect more training data if accuracy is low" << endl;
    cout << "   3. Keep your model files private and secure" << endl;
    
    return 0;
}