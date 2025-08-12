#include <opencv2/opencv.hpp>
#include <opencv2/face.hpp>
#include <iostream>
#include <map>
#include <fstream>
#include <string>
#include <set>
#include <chrono>   // For date and time
#include <ctime>    // For date and time
#include <iomanip>  // For date and time formatting
#include <sstream>  // For string stream manipulation
#include <vector>   // For statistics
#include <algorithm> // For sorting

using namespace cv;
using namespace cv::face;
using namespace std;

// Configuration constants
const string BASE_PATH = "./";  // Adjust this path as needed
const int REQUIRED_CONSECUTIVE_FRAMES = 15;
const double CONFIDENCE_THRESHOLD = 70.0;
const string LATE_TIME_THRESHOLD = "09:00:00";

// Function to get the current date in YYYY-MM-DD format
string getCurrentDate() {
    auto now = chrono::system_clock::now();
    time_t currentTime = chrono::system_clock::to_time_t(now);
    stringstream ss;
    // Format the date as YYYY-MM-DD
    ss << put_time(localtime(&currentTime), "%Y-%m-%d");
    return ss.str();
}

// Function to get the current date and time in YYYY-MM-DD HH:MM:SS format
string getCurrentDateTime() {
    auto now = chrono::system_clock::now();
    time_t currentTime = chrono::system_clock::to_time_t(now);
    stringstream ss;
    // Format the date and time
    ss << put_time(localtime(&currentTime), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

// Function to get current time in HH:MM:SS format
string getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t currentTime = chrono::system_clock::to_time_t(now);
    stringstream ss;
    ss << put_time(localtime(&currentTime), "%H:%M:%S");
    return ss.str();
}

// Function to generate daily attendance report
void generateDailyReport(const string& date) {
    ifstream csvFile(BASE_PATH + "data/attendance.csv");
    ofstream reportFile(BASE_PATH + "reports/daily_report_" + date + ".txt");
    
    if (!reportFile.is_open()) {
        cerr << "Error: Could not create daily report file" << endl;
        return;
    }
    
    vector<string> presentToday;
    
    if (!csvFile.is_open()) {
        cerr << "Warning: No attendance.csv file found. Creating empty report." << endl;
    } else {
        string line;
        bool hasHeader = false;
        
        // Check if file has content and skip header if present
        if (getline(csvFile, line)) {
            if (line.find("Name,Status,Date") != string::npos) {
                hasHeader = true;
            } else {
                // First line is data, not header - process it
                if (!line.empty() && line.find(date) != string::npos) {
                    size_t pos = line.find(',');
                    if (pos != string::npos) {
                        presentToday.push_back(line.substr(0, pos));
                    }
                }
            }
        }
        
        // Process remaining lines
        while (getline(csvFile, line)) {
            if (!line.empty() && line.find(date) != string::npos) {
                size_t pos = line.find(',');
                if (pos != string::npos) {
                    presentToday.push_back(line.substr(0, pos));
                }
            }
        }
        csvFile.close();
    }
    
    reportFile << "=== DAILY ATTENDANCE REPORT ===" << endl;
    reportFile << "Date: " << date << endl;
    reportFile << "Total Present: " << presentToday.size() << endl;
    reportFile << "================================" << endl;
    
    if (presentToday.empty()) {
        reportFile << "No attendance records found for this date." << endl;
    } else {
        for (const string& name : presentToday) {
            reportFile << "✓ " << name << endl;
        }
    }
    
    reportFile.close();
    cerr << "Daily report generated: daily_report_" << date << ".txt" << endl;
}

// Function to display attendance statistics
void displayStats() {
    ifstream csvFile(BASE_PATH + "data/attendance.csv");
    
    cerr << "\n=== ATTENDANCE STATISTICS ===" << endl;
    
    if (!csvFile.is_open()) {
        cerr << "No attendance data available yet." << endl;
        cerr << "=============================" << endl;
        return;
    }
    
    map<string, int> attendanceCount;
    map<string, set<string>> attendanceDates;
    string line;
    bool hasData = false;
    
    // Check if file has content and skip header if present
    if (getline(csvFile, line)) {
        if (line.find("Name,Status,Date") == string::npos) {
            // First line is data, not header - process it
            if (!line.empty()) {
                hasData = true;
                size_t pos1 = line.find(',');
                size_t pos2 = line.find(',', pos1 + 1);
                size_t pos3 = line.find(',', pos2 + 1);
                
                if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
                    string name = line.substr(0, pos1);
                    string date = line.substr(pos2 + 1, pos3 - pos2 - 1);
                    
                    attendanceCount[name]++;
                    attendanceDates[name].insert(date);
                }
            }
        }
    }
    
    // Process remaining lines
    while (getline(csvFile, line)) {
        if (!line.empty()) {
            hasData = true;
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);
            size_t pos3 = line.find(',', pos2 + 1);
            
            if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
                string name = line.substr(0, pos1);
                string date = line.substr(pos2 + 1, pos3 - pos2 - 1);
                
                attendanceCount[name]++;
                attendanceDates[name].insert(date);
            }
        }
    }
    
    if (!hasData || attendanceCount.empty()) {
        cerr << "No attendance records found." << endl;
    } else {
        for (const auto& entry : attendanceCount) {
            cerr << entry.first << ": " << entry.second << " days present" << endl;
        }
    }
    cerr << "=============================" << endl;
    
    csvFile.close();
}

// Function to check if person is late (after configured time)
bool isLate(const string& timeStr) {
    return timeStr > LATE_TIME_THRESHOLD;
}

// Function to create directory if it doesn't exist (Windows)
bool createDirectory(const string& path) {
    string command = "if not exist \"" + path + "\" mkdir \"" + path + "\"";
    return system(command.c_str()) == 0;
}

// Function to save screenshot when attendance is marked
void saveAttendanceScreenshot(const Mat& frame, const string& name) {
    // Ensure screenshots directory exists
    string screenshotDir = BASE_PATH + "data/screenshots";
    createDirectory(screenshotDir);
    
    string filename = screenshotDir + "/" + name + "_" + getCurrentDate() + "_" + getCurrentTime() + ".jpg";
    // Replace colons in filename (Windows doesn't allow colons in filenames)
    replace(filename.begin(), filename.end(), ':', '-');
    
    try {
        bool success = imwrite(filename, frame);
        if (!success) {
            cerr << "Warning: Failed to save screenshot for " << name << endl;
        }
    } catch (const cv::Exception& ex) {
        cerr << "Error saving screenshot: " << ex.what() << endl;
    }
}

int main(int argc, char* argv[]) {
    // Check if running from Java or standalone
    bool runningFromJava = true; // Default to Java mode
    
    // Check command line arguments
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--standalone" || arg == "-s") {
            runningFromJava = false;
        }
    }
    
    // A set to store the names of people who have already been marked present today.
    // This prevents duplicate entries for the same person on the same date.
    set<string> namesPresentToday;
    string todayDate = getCurrentDate();
    
    // Statistics tracking
    map<string, string> firstArrivalTime; // Track first arrival time for each person
    int totalPresentToday = 0;
    
    // Load existing attendance records and parse them to find today's entries
    // Check both TXT and CSV files to get complete picture
    {
        // First try TXT file
        ifstream attendanceRead(BASE_PATH + "data/attendance.txt");
        if (attendanceRead.is_open()) {
            string line;
            while (getline(attendanceRead, line)) {
                if (!line.empty()) {
                    size_t pos_start = line.find(" : ");
                    size_t pos_date = line.find(" on ");
                    
                    // Check if both the name separator and date separator are found
                    if (pos_start != string::npos && pos_date != string::npos) {
                        string nameFromFile = line.substr(0, pos_start);
                        string dateFromFile = line.substr(pos_date + 4, 10); // Extract "YYYY-MM-DD"
                        
                        // If the entry is from today, add the name to our set
                        if (dateFromFile == todayDate) {
                            namesPresentToday.insert(nameFromFile);
                        }
                    }
                }
            }
            attendanceRead.close();
        }
        
        // Also check CSV file for any additional records
        ifstream csvRead(BASE_PATH + "data/attendance.csv");
        if (csvRead.is_open()) {
            string line;
            getline(csvRead, line); // Skip header if present
            
            while (getline(csvRead, line)) {
                if (!line.empty() && line.find(todayDate) != string::npos) {
                    size_t pos = line.find(',');
                    if (pos != string::npos) {
                        string nameFromCSV = line.substr(0, pos);
                        namesPresentToday.insert(nameFromCSV);
                    }
                }
            }
            csvRead.close();
        }
        
        totalPresentToday = namesPresentToday.size();
        
        if (namesPresentToday.empty()) {
            cerr << "Note: No existing attendance records found for today. Starting fresh." << endl;
        } else {
            cerr << "Found " << totalPresentToday << " existing attendance records for today." << endl;
        }
    }
    
    // Load face detector (Haar Cascade)
    CascadeClassifier face_cascade;
    if (!face_cascade.load(BASE_PATH + "models/haarcascade_frontalface_default.xml")) {
        cerr << "Error loading face cascade from " << BASE_PATH << "models/" << endl;
        return -1;
    }
    
    // Load trained face recognition model
    Ptr<LBPHFaceRecognizer> recognizer = LBPHFaceRecognizer::create();
    try {
        recognizer->read(BASE_PATH + "models/face_model.xml");
    } catch (const cv::Exception& ex) {
        cerr << "Error loading face model: " << ex.what() << endl;
        return -1;
    }

    // Load label names from file
    map<int, string> labelNames;
    ifstream labelFile(BASE_PATH + "models/labels.txt");
    if (!labelFile.is_open()) {
        cerr << "Error loading labels.txt from " << BASE_PATH << "models/" << endl;
        return -1;
    }
    int id; string name;
    while (labelFile >> id >> name) {
        labelNames[id] = name;
    }
    labelFile.close();

    VideoCapture cap(0); // Open webcam
    if (!cap.isOpened()) {
        cerr << "Error opening camera" << endl;
        return -1;
    }

    Mat frame, gray;
    Size fixedSize(200, 200);

    // Presence detection parameters
    const int requiredConsecutiveFrames = REQUIRED_CONSECUTIVE_FRAMES;
    map<int, int> recognitionCounters;        // label -> consecutive recognition count
    
    // Performance tracking
    auto startTime = chrono::steady_clock::now();
    int frameCount = 0;
    double fps = 0.0;

    // Open attendance file in append mode (only in standalone mode)
    ofstream attendanceFile;
    if (!runningFromJava) {
        attendanceFile.open(BASE_PATH + "data/attendance.txt", ios::app);
        if (!attendanceFile.is_open()) {
            cerr << "Failed to open attendance.txt for writing" << endl;
            return -1;
        }
    }

    // Check if CSV file exists and has content
    bool csvExists = false;
    bool csvHasHeader = false;
    {
        ifstream csvCheck(BASE_PATH + "data/attendance.csv");
        if (csvCheck.good()) {
            csvExists = true;
            string firstLine;
            if (getline(csvCheck, firstLine)) {
                if (firstLine.find("Name,Status,Date") != string::npos) {
                    csvHasHeader = true;
                }
            }
        }
        csvCheck.close();
    }

    // Open CSV file in append mode
    ofstream csvFile(BASE_PATH + "data/attendance.csv", ios::app);
    if (!csvFile.is_open()) {
        cerr << "Failed to open attendance.csv for writing" << endl;
        return -1;
    }

    // Write CSV headers if file is new or doesn't have proper header
    if (!csvExists || !csvHasHeader) {
        csvFile << "Name,Status,Date,Time,DateTime,Late" << endl;
        cerr << "Created new CSV file with headers." << endl;
    }
    
    // Only display interactive messages if running standalone
    if (!runningFromJava) {
        displayStats();
        cout << "\n=== ATTENDANCE SYSTEM STARTED ===" << endl;
        cout << "Date: " << todayDate << endl;
        cout << "Press 'r' to generate daily report" << endl;
        cout << "Press 's' to show statistics" << endl;
        cout << "Press ESC to exit" << endl;
        cout << "==================================" << endl;
    } else {
        // For Java integration - minimal output
        cerr << "Attendance system started for " << todayDate << endl;
        cerr.flush();
    }

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cvtColor(frame, gray, COLOR_BGR2GRAY);

        vector<Rect> faces;
        face_cascade.detectMultiScale(gray, faces, 1.3, 5);

        bool showPresent = false;
        string presentLabel;

        // Calculate FPS
        frameCount++;
        auto currentTime = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::seconds>(currentTime - startTime);
        if (elapsed.count() >= 1) {
            fps = frameCount / elapsed.count();
            frameCount = 0;
            startTime = currentTime;
        }

        for (const Rect& face : faces) {
            rectangle(frame, face, Scalar(255, 0, 0), 2);

            Mat faceROI = gray(face);
            Mat resizedFace;
            resize(faceROI, resizedFace, fixedSize);

            int label = -1;
            double confidence = 0.0;
            
            recognizer->predict(resizedFace, label, confidence);
            
            string text;
            if (confidence < CONFIDENCE_THRESHOLD && labelNames.find(label) != labelNames.end()) {
                text = labelNames[label];

                // Update recognition count for this label
                recognitionCounters[label]++;

                // Reset counters for other labels
                for (auto& kv : recognitionCounters) {
                    if (kv.first != label) kv.second = 0;
                }

                // Log presence once for today after threshold met
                // Check if the recognition counter has reached the threshold
                // AND if the person has not already been marked present today.
                if (recognitionCounters[label] >= requiredConsecutiveFrames && namesPresentToday.find(labelNames[label]) == namesPresentToday.end()) {
                    string currentDateTime = getCurrentDateTime();
                    string currentTime = getCurrentTime();
                    string record = labelNames[label] + " : present on " + currentDateTime;
                    
                    // Check if late
                    bool late = isLate(currentTime);
                    string lateStatus = late ? "Yes" : "No";
                    
                    // Save to text file (only in standalone mode)
                    if (!runningFromJava && attendanceFile.is_open()) {
                        attendanceFile << record;
                        if (late) attendanceFile << " (LATE)";
                        attendanceFile << endl;
                        attendanceFile.flush();
                    }
                    
                    // Save to CSV file with late status
                    csvFile << labelNames[label] << ",Present," << getCurrentDate() << "," 
                           << currentTime << "," << currentDateTime << "," << lateStatus << endl;
                    csvFile.flush();
                    
                    // Save screenshot
                    saveAttendanceScreenshot(frame, labelNames[label]);
                    
                    // Track statistics
                    firstArrivalTime[labelNames[label]] = currentTime;
                    totalPresentToday++;
                    
                    namesPresentToday.insert(labelNames[label]); // Add to the set for today
                    
                    // Output for Java GUI (stdout) - exactly what Java expects
                    cout << record;
                    if (late) cout << " (LATE)";
                    cout << endl;
                    cout.flush();
                    
                    // Debug info to stderr (won't interfere with Java)
                    cerr << "✓ " << labelNames[label] << " marked present at " << currentTime;
                    if (late) cerr << " (LATE)";
                    cerr << endl;
                    cerr.flush();
                }
                
                // Show "present" on frame if logged for today
                if (namesPresentToday.find(labelNames[label]) != namesPresentToday.end()) {
                    showPresent = true;
                    presentLabel = labelNames[label];
                }
            } else {
                text = "Unknown";
                // Reset all counters if unknown face or low confidence
                for (auto& kv : recognitionCounters) kv.second = 0;
            }

            putText(frame, text, Point(face.x, face.y - 10),
                    FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 255, 0), 2);
        }

        // Display information on frame
        if (showPresent) {
            putText(frame, presentLabel + " : present", Point(10, 30),
                    FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0, 255, 0), 3);
        }
        
        // Display current time and date
        putText(frame, getCurrentDateTime(), Point(10, frame.rows - 60),
                FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 2);
        
        // Display FPS
        putText(frame, "FPS: " + to_string((int)fps), Point(10, frame.rows - 30),
                FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 2);
        
        // Display today's attendance count
        putText(frame, "Present Today: " + to_string(totalPresentToday), Point(10, frame.rows - 90),
                FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 255), 2);

        // Save the current frame for Java GUI to display
        try {
            imwrite(BASE_PATH + "current_frame.jpg", frame);
        } catch (const cv::Exception& ex) {
            cerr << "Error saving frame: " << ex.what() << endl;
        }

        // Handle keyboard input (only for standalone mode)
        int key = waitKey(1) & 0xFF;
        if (key == 27) { // ESC key
            break;
        } else if (!runningFromJava && (key == 'r' || key == 'R')) { // Generate report
            generateDailyReport(todayDate);
        } else if (!runningFromJava && (key == 's' || key == 'S')) { // Show statistics
            displayStats();
        }
    }

    // Generate final daily report (only in standalone mode)
    if (!runningFromJava) {
        generateDailyReport(todayDate);
        cout << "\n=== SESSION SUMMARY ===" << endl;
        cout << "Total people present today: " << totalPresentToday << endl;
        cout << "Session ended at: " << getCurrentDateTime() << endl;
        cout << "========================" << endl;
    } else {
        // For Java - just send final count to stderr
        cerr << "Session ended. Total present today: " << totalPresentToday << endl;
    }

    if (attendanceFile.is_open()) {
        attendanceFile.close();
    }
    csvFile.close();
    cap.release();
    destroyAllWindows();
    return 0;
}