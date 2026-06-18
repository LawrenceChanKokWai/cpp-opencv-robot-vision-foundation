# Environment Setup

## Objective

Set up a  C++ computer vision development environment for robotics and humanoid robotics.

---

# Installed Components

| Component | Purpose |
| - | - |
| Homebrew  | Package manager |
| OpenCV 4  | Computer vision library |
| CMake | Build system |
| Git | Version control |
| pkg-config | Package discovery |
| g++ / clang++ | C++ compiler |
| VS Code | IDE |
| C++20 | Language standard |

---

# Homebrew

Verify installation:

```bash
brew --version
```

Example:

```text
Homebrew 5.1.3
```

---

# Install Dependencies

```bash
brew install opencv cmake git pkg-config
```

---

# Verify CMake

```bash
cmake --version
```

Example:

```text
cmake version 3.31.6
```

---

# Verify Git

```bash
git --version
```

Example:

```text
git version 2.40.1
```

---

# Verify OpenCV

```bash
brew info opencv
```

Example:

```text
opencv 4.13.0
```

---

# Verify OpenCV Version

```bash
pkg-config --modversion opencv4
```

Example:

```text
4.13.0
```

---

# Verify Include Path

```bash
pkg-config --cflags opencv4
```

Example:

```text
-I/opt/homebrew/opt/opencv/include/opencv4
```

---

# Verify OpenCV Libraries

```bash
pkg-config --libs opencv4
```

Example:

```text
-lopencv_core
-lopencv_imgproc
-lopencv_highgui
...
```

---

# Build Process

Generate build files:

```bash
mkdir build
cd build

cmake ..
```

Compile:

```bash
make
```

Run:

```bash
./app
```

---

# Compiler

Check compiler:

```bash
g++ --version
```

or

```bash
clang++ --version
```

---

# VS Code IntelliSense

OpenCV include path:

```text
/opt/homebrew/opt/opencv/include/opencv4
```

Example:

```json
{
    "configurations": [
        {
            "name": "macOS",
            "includePath": [
                "${workspaceFolder}/**",
                "/opt/homebrew/opt/opencv/include/opencv4"
            ],
            "compilerPath": "/usr/bin/g++",
            "cppStandard": "c++20",
            "intelliSenseMode": "macos-gcc-arm64"
        }
    ],
    "version": 4
}
```

---

# Toolchain

```text
Homebrew
↓
OpenCV
↓
CMake
↓
Compiler
↓
Executable
```

---

# Future Stack

```text
OpenCV
↓
Eigen
↓
ROS2
↓
MoveIt
↓
Gazebo
↓
Humanoid Robotics
```
