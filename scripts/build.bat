@echo off
REM Face Recognition Attendance System Build Script for Windows
REM This script builds both C++ and Java components

setlocal enabledelayedexpansion

echo 🚀 Building Face Recognition Attendance System...

REM Check if Visual Studio compiler is available
where cl >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] Visual Studio compiler (cl.exe) not found!
    echo Please run this script from a Visual Studio Developer Command Prompt.
    echo Or install Visual Studio Build Tools.
    pause
    exit /b 1
)

REM Check if Java is installed
where javac >nul 2>nul
if %errorlevel% neq 0 (
    echo [ERROR] Java compiler (javac) not found!
    echo Please install JDK 8 or higher and add it to PATH.
    pause
    exit /b 1
)

echo [INFO] Found Visual Studio compiler and Java compiler.

REM Create necessary directories
echo [INFO] Creating directory structure...
if not exist "build\bin" mkdir "build\bin"
if not exist "data\screenshots" mkdir "data\screenshots"
if not exist "reports" mkdir "reports"
if not exist "models" mkdir "models"

REM Build C++ component
echo [INFO] Building C++ component...

REM You need to adjust these paths to match your OpenCV installation
set OPENCV_DIR=C:\opencv\build
set OPENCV_INCLUDE=%OPENCV_DIR%\include
set OPENCV_LIB=%OPENCV_DIR%\x64\vc16\lib

REM Check if OpenCV paths exist
if not exist "%OPENCV_INCLUDE%" (
    echo [ERROR] OpenCV include directory not found at: %OPENCV_INCLUDE%
    echo Please update OPENCV_DIR in this script to match your OpenCV installation.
    pause
    exit /b 1
)

if not exist "%OPENCV_LIB%" (
    echo [ERROR] OpenCV library directory not found at: %OPENCV_LIB%
    echo Please update OPENCV_DIR in this script to match your OpenCV installation.
    pause
    exit /b 1
)

REM Compile main recognition system
cl src\cpp\recognize.cpp /std:c++17 /I"%OPENCV_INCLUDE%" /EHsc /Fe:build\bin\recognize.exe ^
   /link /LIBPATH:"%OPENCV_LIB%" ^
   opencv_world4*d.lib opencv_face4*d.lib

if %errorlevel% neq 0 (
    echo [ERROR] Main recognition system compilation failed!
    echo Make sure OpenCV is properly installed and paths are correct.
    pause
    exit /b 1
)

REM Compile training scripts
cl scripts\train_model.cpp /std:c++17 /I"%OPENCV_INCLUDE%" /EHsc /Fe:build\bin\train_model.exe ^
   /link /LIBPATH:"%OPENCV_LIB%" ^
   opencv_world4*d.lib opencv_face4*d.lib

if %errorlevel% neq 0 (
    echo [ERROR] Training script compilation failed!
    pause
    exit /b 1
)

cl scripts\resize_images.cpp /std:c++17 /I"%OPENCV_INCLUDE%" /EHsc /Fe:build\bin\resize_images.exe ^
   /link /LIBPATH:"%OPENCV_LIB%" ^
   opencv_world4*d.lib opencv_face4*d.lib

if %errorlevel% neq 0 (
    echo [ERROR] Image preprocessing script compilation failed!
    pause
    exit /b 1
)

echo [INFO] C++ component and training scripts built successfully.

REM Build Java component
echo [INFO] Building Java component...
cd src\java
javac -cp . AttendanceTakerUI.java
if %errorlevel% neq 0 (
    echo [ERROR] Java compilation failed!
    cd ..\..
    pause
    exit /b 1
)
cd ..\..

REM Copy Java classes to build directory
copy "src\java\*.class" "build\bin\" >nul 2>nul

echo [INFO] Java component built successfully.

REM Copy required files
echo [INFO] Copying required files...

REM Copy models if they exist
if exist "models\*" (
    copy "models\*" "build\bin\" >nul 2>nul
) else (
    echo [WARNING] No model files found in models\ directory
)

REM Create sample labels.txt if it doesn't exist
if not exist "build\bin\labels.txt" (
    echo [WARNING] Creating sample labels.txt file...
    echo 0 John_Doe > "build\bin\labels.txt"
    echo 1 Jane_Smith >> "build\bin\labels.txt"
    echo [WARNING] Please update build\bin\labels.txt with your actual face labels.
)

echo [INFO] Files copied successfully.

echo.
echo ✅ Build completed successfully!
echo.
echo To use the system:
echo   1. Preprocess images: build\bin\resize_images.exe raw_photos processed_dataset
echo   2. Train model: build\bin\train_model.exe processed_dataset models\face_model.xml models\labels.txt
echo   3. Run recognition: build\bin\recognize.exe --standalone
echo   4. Or use Java GUI: cd build\bin ^&^& java AttendanceTakerUI
echo.
echo Required files (download separately):
echo   - haarcascade_frontalface_default.xml (from OpenCV repository)
echo   - Your own training dataset (keep private!)
echo.

pause