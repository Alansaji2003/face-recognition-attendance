/**
 * Image Preprocessing and Resizing Script
 * 
 * This script preprocesses images for face recognition training by:
 * - Detecting faces in images
 * - Extracting and cropping face regions
 * - Resizing to standard dimensions
 * - Applying image enhancements
 * - Organizing output by person
 * 
 * Usage:
 *   ./resize_images <input_dir> <output_dir> [options]
 * 
 * @author Alan Saji
 * @version 1.0
 */

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <map>

using namespace cv;
using namespace std;
namespace fs = std::filesystem;

// Configuration
struct Config {
    Size target_size = Size(200, 200);
    double scale_factor = 1.1;
    int min_neighbors = 5;
    bool enhance_images = true;
    bool create_augmented = false;
    int augmented_count = 3;
    string cascade_path = "models/haarcascade_frontalface_default.xml";
};

/**
 * Load face detector
 */
bool loadFaceDetector(CascadeClassifier& face_cascade, const Config& config) {
    vector<string> cascade_paths = {
        config.cascade_path,
        "haarcascade_frontalface_default.xml",
        "models/haarcascade_frontalface_default.xml",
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
    return false;
}

/**
 * Enhance image quality
 */
Mat enhanceImage(const Mat& image) {
    Mat enhanced;
    
    // Convert to LAB color space for better enhancement
    Mat lab;
    cvtColor(image, lab, COLOR_BGR2LAB);
    
    // Split channels
    vector<Mat> lab_planes;
    split(lab, lab_planes);
    
    // Apply CLAHE to L channel (lightness)
    Ptr<CLAHE> clahe = createCLAHE();
    clahe->setClipLimit(2.0);
    clahe->apply(lab_planes[0], lab_planes[0]);
    
    // Merge channels back
    merge(lab_planes, lab);
    
    // Convert back to BGR
    cvtColor(lab, enhanced, COLOR_LAB2BGR);
    
    // Apply slight Gaussian blur to reduce noise
    GaussianBlur(enhanced, enhanced, Size(3, 3), 0);
    
    return enhanced;
}

/**
 * Create augmented versions of an image
 */
vector<Mat> createAugmentedImages(const Mat& image, int count) {
    vector<Mat> augmented;
    
    for (int i = 0; i < count; i++) {
        Mat aug = image.clone();
        
        // Random brightness adjustment
        double brightness = 0.8 + (rand() % 40) / 100.0; // 0.8 to 1.2
        aug.convertTo(aug, -1, brightness, 0);
        
        // Random rotation (small angles)
        double angle = -10 + (rand() % 20); // -10 to +10 degrees
        if (abs(angle) > 2) { // Only apply if significant
            Point2f center(aug.cols / 2.0, aug.rows / 2.0);
            Mat rotation_matrix = getRotationMatrix2D(center, angle, 1.0);
            warpAffine(aug, aug, rotation_matrix, aug.size());
        }
        
        // Random horizontal flip (50% chance)
        if (rand() % 2 == 0) {
            flip(aug, aug, 1);
        }
        
        augmented.push_back(aug);
    }
    
    return augmented;
}

/**
 * Process a single image
 */
vector<Mat> processImage(const Mat& image, const CascadeClassifier& face_cascade, 
                        const Config& config) {
    vector<Mat> processed_faces;
    
    if (image.empty()) {
        return processed_faces;
    }
    
    // Convert to grayscale for face detection
    Mat gray;
    cvtColor(image, gray, COLOR_BGR2GRAY);
    
    // Detect faces
    vector<Rect> faces;
    face_cascade.detectMultiScale(gray, faces, config.scale_factor, config.min_neighbors);
    
    if (faces.empty()) {
        return processed_faces;
    }
    
    // Process each detected face
    for (const Rect& face_rect : faces) {
        // Extract face region with some padding
        int padding = 20;
        Rect padded_rect(
            max(0, face_rect.x - padding),
            max(0, face_rect.y - padding),
            min(image.cols - max(0, face_rect.x - padding), face_rect.width + 2 * padding),
            min(image.rows - max(0, face_rect.y - padding), face_rect.height + 2 * padding)
        );
        
        Mat face_roi = image(padded_rect);
        
        // Enhance image quality if requested
        if (config.enhance_images) {
            face_roi = enhanceImage(face_roi);
        }
        
        // Resize to target size
        Mat resized_face;
        resize(face_roi, resized_face, config.target_size);
        
        processed_faces.push_back(resized_face);
        
        // Create augmented versions if requested
        if (config.create_augmented) {
            vector<Mat> augmented = createAugmentedImages(resized_face, config.augmented_count);
            processed_faces.insert(processed_faces.end(), augmented.begin(), augmented.end());
        }
    }
    
    return processed_faces;
}

/**
 * Process all images in a directory
 */
bool processDirectory(const string& input_dir, const string& output_dir, 
                     const CascadeClassifier& face_cascade, const Config& config) {
    
    if (!fs::exists(input_dir)) {
        cerr << "❌ Error: Input directory does not exist: " << input_dir << endl;
        return false;
    }
    
    // Create output directory
    fs::create_directories(output_dir);
    
    int total_images = 0;
    int processed_images = 0;
    int total_faces = 0;
    
    cout << "\n📁 Processing directory: " << input_dir << endl;
    
    // Process each subdirectory (person)
    for (const auto& person_dir : fs::directory_iterator(input_dir)) {
        if (!person_dir.is_directory()) continue;
        
        string person_name = person_dir.path().filename().string();
        string person_output_dir = output_dir + "/" + person_name;
        fs::create_directories(person_output_dir);
        
        cout << "👤 Processing: " << person_name << endl;
        
        int person_images = 0;
        int person_faces = 0;
        
        // Process each image file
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
            person_images++;
            
            // Load and process image
            Mat image = imread(image_file.path().string());
            vector<Mat> faces = processImage(image, face_cascade, config);
            
            if (!faces.empty()) {
                processed_images++;
                
                // Save processed faces
                for (size_t i = 0; i < faces.size(); i++) {
                    string output_filename = person_output_dir + "/" + 
                                           image_file.path().stem().string() + 
                                           "_face_" + to_string(i) + ".jpg";
                    
                    if (imwrite(output_filename, faces[i])) {
                        total_faces++;
                        person_faces++;
                    }
                }
            } else {
                cout << "   ⚠️  No faces detected in: " << image_file.path().filename() << endl;
            }
            
            // Progress update
            if (total_images % 10 == 0) {
                cout << "   Processed " << processed_images << "/" << total_images << " images..." << endl;
            }
        }
        
        cout << "   ✓ " << person_faces << " faces extracted from " << person_images << " images" << endl;
    }
    
    cout << "\n📊 Processing Summary:" << endl;
    cout << "   Total images: " << total_images << endl;
    cout << "   Successfully processed: " << processed_images << endl;
    cout << "   Total faces extracted: " << total_faces << endl;
    cout << "   Success rate: " << (processed_images * 100.0 / total_images) << "%" << endl;
    
    return true;
}

/**
 * Display usage information
 */
void showUsage(const string& program_name) {
    cout << "Image Preprocessing and Resizing Script" << endl;
    cout << "======================================" << endl;
    cout << endl;
    cout << "Usage:" << endl;
    cout << "  " << program_name << " <input_dir> <output_dir> [options]" << endl;
    cout << endl;
    cout << "Parameters:" << endl;
    cout << "  input_dir    : Directory containing raw images organized by person" << endl;
    cout << "  output_dir   : Directory to save processed images" << endl;
    cout << endl;
    cout << "Options:" << endl;
    cout << "  --size WxH           : Target face size (default: 200x200)" << endl;
    cout << "  --no-enhance         : Disable image enhancement" << endl;
    cout << "  --augment N          : Create N augmented versions per face" << endl;
    cout << "  --cascade PATH       : Path to face cascade file" << endl;
    cout << endl;
    cout << "Input Structure:" << endl;
    cout << "  input_dir/" << endl;
    cout << "  ├── person1/" << endl;
    cout << "  │   ├── photo1.jpg" << endl;
    cout << "  │   └── photo2.jpg" << endl;
    cout << "  ├── person2/" << endl;
    cout << "  │   └── ..." << endl;
    cout << "  └── ..." << endl;
    cout << endl;
    cout << "Output Structure:" << endl;
    cout << "  output_dir/" << endl;
    cout << "  ├── person1/" << endl;
    cout << "  │   ├── photo1_face_0.jpg" << endl;
    cout << "  │   └── photo2_face_0.jpg" << endl;
    cout << "  └── ..." << endl;
    cout << endl;
    cout << "Example:" << endl;
    cout << "  " << program_name << " ./raw_photos ./processed_dataset --size 200x200 --augment 3" << endl;
}

/**
 * Parse command line arguments
 */
Config parseArguments(int argc, char* argv[]) {
    Config config;
    
    for (int i = 3; i < argc; i++) {
        string arg = argv[i];
        
        if (arg == "--size" && i + 1 < argc) {
            string size_str = argv[++i];
            size_t x_pos = size_str.find('x');
            if (x_pos != string::npos) {
                int width = stoi(size_str.substr(0, x_pos));
                int height = stoi(size_str.substr(x_pos + 1));
                config.target_size = Size(width, height);
            }
        } else if (arg == "--no-enhance") {
            config.enhance_images = false;
        } else if (arg == "--augment" && i + 1 < argc) {
            config.augmented_count = stoi(argv[++i]);
            config.create_augmented = true;
        } else if (arg == "--cascade" && i + 1 < argc) {
            config.cascade_path = argv[++i];
        }
    }
    
    return config;
}

int main(int argc, char* argv[]) {
    cout << "🖼️  Image Preprocessing and Resizing Script" << endl;
    cout << "===========================================" << endl;
    
    // Check minimum arguments
    if (argc < 3) {
        showUsage(argv[0]);
        return -1;
    }
    
    string input_dir = argv[1];
    string output_dir = argv[2];
    Config config = parseArguments(argc, argv);
    
    cout << "📋 Configuration:" << endl;
    cout << "   Input directory: " << input_dir << endl;
    cout << "   Output directory: " << output_dir << endl;
    cout << "   Target size: " << config.target_size.width << "x" << config.target_size.height << endl;
    cout << "   Image enhancement: " << (config.enhance_images ? "enabled" : "disabled") << endl;
    cout << "   Data augmentation: " << (config.create_augmented ? "enabled (" + to_string(config.augmented_count) + " per face)" : "disabled") << endl;
    
    // Load face detector
    CascadeClassifier face_cascade;
    if (!loadFaceDetector(face_cascade, config)) {
        return -1;
    }
    
    // Process images
    if (!processDirectory(input_dir, output_dir, face_cascade, config)) {
        return -1;
    }
    
    cout << "\n🎉 Image preprocessing completed successfully!" << endl;
    cout << "📁 Processed images saved to: " << output_dir << endl;
    cout << "\n💡 Next steps:" << endl;
    cout << "   1. Review the processed images for quality" << endl;
    cout << "   2. Remove any incorrectly detected faces" << endl;
    cout << "   3. Use the processed dataset to train your model" << endl;
    cout << "   4. Run: ./train_model " << output_dir << " model.xml labels.txt" << endl;
    
    return 0;
}