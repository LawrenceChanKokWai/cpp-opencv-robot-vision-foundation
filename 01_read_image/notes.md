# 01 - Camera

## Objective

How to:
* Read an image from disk.
* Store the image in memory.
* Display the image in a window.
* Understand the basic image processing flow.

---

# Folder Structure

```text
01_camera/

├── CMakeLists.txt
├── main.cpp
├── images/
│     └── robot.jpg
└── build/
```

---

# main.cpp

```cpp
#include <opencv2/opencv.hpp>
#include <iostream>

int main()
{
    // Read image from disk
    cv::Mat image =
        cv::imread("../images/robot.jpg");

    // Check whether image loading failed
    if (image.empty())
    {
        std::cout
            << "Image not found."
            << std::endl;

        return -1;
    }

    // Display image
    cv::imshow(
        "Robot Image",
        image
    );

    // Wait until a key is pressed
    cv::waitKey(0);

    // Close all windows
    cv::destroyAllWindows();

    return 0;
}
```

---

# Important Concepts

## cv::Mat

```cpp
cv::Mat image;
```

`cv::Mat` stands for Matrix.

Images are matrices.

Everything in computer vision starts with:

```text
Image
↓
Matrix
↓
Numbers
```

---

## cv::imread()

```cpp
cv::imread("../images/robot.jpg");
```

Reads an image file from disk.

Returns:

```cpp
cv::Mat
```

If loading fails:

```cpp
image.empty()
```

returns:

```cpp
true
```

---

## image.empty()

```cpp
if (image.empty())
```

Checks whether the image was loaded successfully.

Possible causes of failure:

* Wrong filename.
* Wrong extension.
* Wrong path.
* Missing image.

---

## cv::imshow()

```cpp
cv::imshow(
    "Robot Image",
    image
);
```

Creates a window and displays the image.

Parameters:

1. Window title.

```cpp
"Robot Image"
```

2. Image matrix.

```cpp
image
```

---

## cv::waitKey()

```cpp
cv::waitKey(0);
```

Wait forever until a key is pressed.

Without it:

```text
Window opens
↓
Program finishes
↓
Window closes immediately
```

---

## cv::destroyAllWindows()

```cpp
cv::destroyAllWindows();
```

Closes all OpenCV windows.

---

# Build Instructions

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

# Execution Flow

```text
robot.jpg
↓
cv::imread()
↓
cv::Mat
↓
cv::imshow()
↓
Window
↓
cv::waitKey()
↓
cv::destroyAllWindows()
```

---

# Key Takeaway

Images are matrices.

```text
Image
↓
Matrix
↓
Numbers
```

Everything in computer vision and robotics begins with:

```cpp
cv::Mat
```

---

# Future Progression

```text
Image
↓
Grayscale
↓
Blur
↓
Edge Detection
↓
Contours
↓
Object Detection
↓
Coordinates
↓
Robot Arm
↓
Humanoid Robotics
```

---

# Completed

✓ OpenCV environment setup

✓ CMake project

✓ Read image

✓ Display image

✓ Understand cv::Mat

✓ Understand image loading flow
