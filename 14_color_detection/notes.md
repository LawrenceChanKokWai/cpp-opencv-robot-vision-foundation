# 14 - Color Detection

## Overview

This lesson demonstrates how to detect a specific color in an image using **C++** and **OpenCV**.

The program converts an image from **BGR** to **HSV**, creates a color mask using `cv::inRange()`, and displays only the detected color region using `cv::bitwise_and()`.

---

## Objective

Learn how to:

* Convert an image from BGR to HSV.
* Detect a selected color range.
* Create a binary mask.
* Extract the detected color from the original image.
* Understand why color detection is useful in robotics.

---

## Computer Vision Pipeline

```text
Original Image
↓
Convert BGR to HSV
↓
Define HSV Color Range
↓
Create Mask
↓
Apply Mask to Original Image
↓
Display Detected Color
```

---

## Folder Structure

```text
14_color_detection/

├── CMakeLists.txt
├── main.cpp
├── README.md
├── notes.md
├── images/
│   └── robot.jpg
└── build/
```

---

## Technologies Used

```text
C++20
OpenCV
CMake
Git
macOS
```

---

## main.cpp

```cpp
#include <iostream>
#include <opencv2/opencv.hpp>

int main()
{
    // Read image
    cv::Mat image =
        cv::imread("../images/robot.jpg");

    // Check image
    if (image.empty())
    {
        std::cout
            << "Image Not Found"
            << std::endl;

        return -1;
    }

    // Convert BGR image to HSV
    cv::Mat hsv_image;

    cv::cvtColor(
        image,
        hsv_image,
        cv::COLOR_BGR2HSV
    );

    // Create mask image
    cv::Mat mask;

    // Detect green color range
    cv::Scalar lower_green(35, 50, 50);
    cv::Scalar upper_green(85, 255, 255);

    cv::inRange(
        hsv_image,
        lower_green,
        upper_green,
        mask
    );

    // Print number of detected pixels
    std::cout
        << "Detected pixels: "
        << cv::countNonZero(mask)
        << std::endl;

    // Create result image
    cv::Mat result;

    cv::bitwise_and(
        image,
        image,
        result,
        mask
    );

    // Display images
    cv::imshow(
        "Original",
        image
    );

    cv::imshow(
        "HSV",
        hsv_image
    );

    cv::imshow(
        "Mask",
        mask
    );

    cv::imshow(
        "Detected Green",
        result
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

## CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.20)

project(14ColorDetection)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(app main.cpp)

target_link_libraries(app PRIVATE ${OpenCV_LIBS})
```

---

## Build and Run

From inside the lesson folder:

```bash
mkdir build
cd build
cmake ..
make
./app
```

If the `build` folder already exists:

```bash
rm -rf build
mkdir build
cd build
cmake ..
make
./app
```

---

## Important OpenCV Functions

### `cv::cvtColor()`

```cpp
cv::cvtColor(
    image,
    hsv_image,
    cv::COLOR_BGR2HSV
);
```

Converts the image from BGR to HSV.

---

### `cv::inRange()`

```cpp
cv::inRange(
    hsv_image,
    lower_green,
    upper_green,
    mask
);
```

Checks whether each pixel is inside the selected HSV range.

If the pixel matches the range:

```text
White pixel in mask
```

If the pixel does not match:

```text
Black pixel in mask
```

---

### `cv::bitwise_and()`

```cpp
cv::bitwise_and(
    image,
    image,
    result,
    mask
);
```

Keeps only the pixels where the mask is white.

---

### `cv::countNonZero()`

```cpp
cv::countNonZero(mask)
```

Counts how many white pixels exist in the mask.

This is useful for debugging color detection.

Example:

```text
Detected pixels: 0
```

means no pixels were detected in the selected color range.

---

## HSV Color Ranges

### Green

```cpp
cv::Scalar lower_green(35, 50, 50);
cv::Scalar upper_green(85, 255, 255);
```

Wider green range:

```cpp
cv::Scalar lower_green(25, 20, 20);
cv::Scalar upper_green(95, 255, 255);
```

---

### Blue

```cpp
cv::Scalar lower_blue(90, 50, 50);
cv::Scalar upper_blue(130, 255, 255);
```

---

### Yellow

```cpp
cv::Scalar lower_yellow(20, 50, 50);
cv::Scalar upper_yellow(35, 255, 255);
```

---

### Red

Red is special because it wraps around the HSV hue range.

Use two masks:

```cpp
cv::Mat mask1;
cv::Mat mask2;
cv::Mat mask;

cv::Scalar lower_red1(0, 50, 50);
cv::Scalar upper_red1(10, 255, 255);

cv::Scalar lower_red2(160, 50, 50);
cv::Scalar upper_red2(179, 255, 255);

cv::inRange(
    hsv_image,
    lower_red1,
    upper_red1,
    mask1
);

cv::inRange(
    hsv_image,
    lower_red2,
    upper_red2,
    mask2
);

mask = mask1 + mask2;
```

---

## Expected Windows

The program displays four windows:

```text
Original
HSV
Mask
Detected Green
```

### Original

Shows the original image.

### HSV

Shows the HSV version of the image.

This window may look strange because HSV data is not meant to be viewed like a normal BGR image.

### Mask

Shows the detected color as white.

```text
White = detected color
Black = not detected
```

### Detected Green

Shows only the detected green area from the original image.

---

## Troubleshooting

### Mask is fully black

If the mask is black, it means no pixels matched the selected HSV range.

Example:

```text
Detected pixels: 0
```

Possible reasons:

* The image does not contain the selected color.
* The HSV range is too narrow.
* Lighting changes the perceived color.
* The object color is not actually green.
* The image contains red, pink, blue, or other colors instead.

Try a wider range:

```cpp
cv::Scalar lower_green(25, 20, 20);
cv::Scalar upper_green(95, 255, 255);
```

Or detect another color such as red, blue, or yellow.

---

### HSV window looks strange

This is normal.

The HSV image is used for processing, not for normal viewing.

The most important window is:

```text
Mask
```

---

## Robotics Perspective

Color detection is useful when a robot needs to find known colored targets.

Example:

```text
Camera
↓
Detect colored object
↓
Find mask
↓
Find contour
↓
Find center point
↓
Move robot arm
```

Color detection is commonly used for:

* Colored balls.
* Colored blocks.
* Navigation markers.
* Robot calibration targets.
* Simple pick-and-place systems.

---

## Color Detection vs YOLO

Color detection is:

```text
Fast
Simple
Lightweight
Good for controlled environments
```

YOLO is:

```text
More powerful
AI-based
Can detect learned objects
Better for complex scenes
```

Both are useful in robotics.

---

## Key Takeaways

* OpenCV reads images in BGR format.
* HSV is better for color detection.
* `cv::inRange()` creates a mask.
* White pixels in the mask mean detected color.
* Black pixels mean not detected.
* `cv::bitwise_and()` extracts the detected color region.
* HSV ranges must be adjusted based on image color and lighting.
