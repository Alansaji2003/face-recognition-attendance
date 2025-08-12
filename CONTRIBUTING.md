# Contributing to Face Recognition Attendance System

Thank you for your interest in contributing! This document provides guidelines for contributing to this project.

## 🤝 How to Contribute

### Reporting Issues
- Use the GitHub issue tracker
- Provide detailed description of the problem
- Include system information (OS, OpenCV version, Java version)
- Add steps to reproduce the issue
- Include error messages and logs

### Suggesting Features
- Open an issue with the "enhancement" label
- Describe the feature and its benefits
- Provide use cases and examples
- Consider implementation complexity

### Code Contributions

#### 1. Fork and Clone
```bash
git clone https://github.com/Alansaji2003/face-recognition-attendance.git
cd face-recognition-attendance
```

#### 2. Create a Branch
```bash
git checkout -b feature/your-feature-name
# or
git checkout -b bugfix/issue-number
```

#### 3. Make Changes
- Follow the coding standards below
- Add tests if applicable
- Update documentation
- Test your changes thoroughly

#### 4. Commit Changes
```bash
git add .
git commit -m "feat: add new feature description"
# or
git commit -m "fix: resolve issue with specific problem"
```

#### 5. Push and Create PR
```bash
git push origin feature/your-feature-name
```
Then create a Pull Request on GitHub.

## 📝 Coding Standards

### C++ Guidelines
```cpp
// Use meaningful variable names
string currentDateTime = getCurrentDateTime();

// Prefer const correctness
const int REQUIRED_FRAMES = 15;

// Use RAII for resource management
{
    ifstream file("path/to/file.txt");
    // File automatically closed
}

// Handle errors appropriately
if (!file.is_open()) {
    cerr << "Error: Could not open file" << endl;
    return -1;
}

// Use modern C++ features
auto now = chrono::system_clock::now();
```

### Java Guidelines
```java
// Follow Java naming conventions
private final JLabel cameraLabel;
private static final int FRAME_REFRESH_RATE = 200;

// Use proper exception handling
try {
    // risky operation
} catch (IOException e) {
    // handle appropriately
}

// Prefer composition over inheritance
private final Timer frameRefreshTimer;
```

### General Guidelines
- **Comments**: Explain why, not what
- **Functions**: Keep them small and focused
- **Error Handling**: Always handle edge cases
- **Performance**: Consider memory and CPU usage
- **Security**: Validate inputs and handle sensitive data properly

## 🧪 Testing

### Before Submitting
- [ ] Code compiles without warnings
- [ ] All existing functionality works
- [ ] New features are tested
- [ ] Documentation is updated
- [ ] No memory leaks (for C++)
- [ ] Cross-platform compatibility considered

### Test Cases to Verify
- [ ] Face detection works with different lighting
- [ ] Attendance tracking prevents duplicates
- [ ] File I/O handles missing/corrupted files
- [ ] GUI responds properly to user actions
- [ ] Late detection works correctly
- [ ] Screenshot capture functions
- [ ] CSV/TXT output formats are correct

## 📚 Documentation

### Code Documentation
- Add comments for complex algorithms
- Document function parameters and return values
- Explain non-obvious design decisions
- Update README.md for new features

### API Documentation
- Document public interfaces
- Provide usage examples
- Explain configuration options
- Include troubleshooting tips

## 🏗️ Project Structure

When adding new files, follow this structure:
```
src/
├── cpp/           # C++ source files
├── java/          # Java source files
└── common/        # Shared utilities

models/            # ML models and cascades
data/              # Runtime data files
docs/              # Additional documentation
scripts/           # Build and utility scripts
tests/             # Test files
```

## 🔄 Pull Request Process

1. **Description**: Provide clear description of changes
2. **Testing**: Include test results and screenshots
3. **Documentation**: Update relevant documentation
4. **Review**: Address reviewer feedback promptly
5. **Merge**: Squash commits if requested

### PR Template
```markdown
## Description
Brief description of changes

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Testing
- [ ] Tested on Windows/Linux/macOS
- [ ] All existing tests pass
- [ ] New tests added (if applicable)

## Screenshots
(If applicable)

## Checklist
- [ ] Code follows style guidelines
- [ ] Self-review completed
- [ ] Documentation updated
- [ ] No new warnings introduced
```

## 🚀 Development Setup

### Prerequisites
- Git
- C++17 compiler
- OpenCV 4.x with contrib
- Java 8+
- CMake (optional)

### Quick Start
```bash
# Clone and setup
git clone <your-fork>
cd face-recognition-attendance

# Build C++
mkdir build && cd build
cmake .. && make

# Test Java
cd ../src/java
javac AttendanceTakerUI.java
java AttendanceTakerUI
```

## 🎯 Areas for Contribution

### High Priority
- [ ] Cross-platform build improvements
- [ ] Performance optimizations
- [ ] Better error handling
- [ ] Unit tests
- [ ] Documentation improvements

### Medium Priority
- [ ] Web interface
- [ ] Database integration
- [ ] Configuration file support
- [ ] Logging system
- [ ] Multi-language support

### Low Priority
- [ ] Mobile app
- [ ] Cloud integration
- [ ] Advanced analytics
- [ ] Plugin system
- [ ] Theme customization

## 📞 Getting Help

- **Issues**: Use GitHub issues for bugs and questions
- **Discussions**: Use GitHub discussions for general questions
- **Email**: Contact via GitHub issues for security concerns

## 🏆 Recognition

Contributors will be:
- Listed in the README.md
- Mentioned in release notes
- Given appropriate credit in code comments

Thank you for contributing! 🎉