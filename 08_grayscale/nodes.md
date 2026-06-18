# Lesson 8 - Grayscale

## Objective

Learn how to:

* Convert a color image into a grayscale image.
* Understand image channels.
* Understand why grayscale images are widely used in computer vision.

---

# Folder Structure

```text
08_grayscale/

├── CMakeLists.txt
├── main.cpp
├── notes.md
├── environment.md
├── images/
│     └── robot.jpg
└── build/
```

---

# main.cpp

```cpp
#include <iostream>
#include <opencv2/opencv.hpp>

int main()
{
    // Read image
    cv::Mat image =
        cv::imread(
            "../images/robot.jpg"
        );

    // Verify image loaded
    if (image.empty())
    {
        std::cout
            << "Image Not Found"
            << std::endl;

        return -1;
    }

    // Grayscale image
    cv::Mat gray_image;

    // Convert BGR to grayscale
    cv::cvtColor(
        image,
        gray_image,
        cv::COLOR_BGR2GRAY
    );

    // Print channels
    std::cout
        << "Original Channels: "
        << image.channels()
        << std::endl;

    std::cout
        << "Gray Channels: "
        << gray_image.channels()
        << std::endl;

    // Display images
    cv::imshow(
        "Original",
        image
    );

    cv::imshow(
        "Grayscale",
        gray_image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# cv::cvtColor()

```cpp
cv::cvtColor(
    source,
    destination,
    conversionCode
);
```

Converts one image format into another.

---

# Source

```cpp
image
```

Original image.

---

# Destination

```cpp
gray_image
```

Output image.

---

# Conversion Code

```cpp
cv::COLOR_BGR2GRAY
```

Converts:

```text
BGR
↓
Grayscale
```

---

# Channels

### Color Image

```cpp
image.channels()
```

Returns:

```text
3
```

because OpenCV uses:

```text
Blue
Green
Red
```

---

### Grayscale Image

```cpp
gray_image.channels()
```

Returns:

```text
1
```

because grayscale images store only brightness information.

---

# Matrix Representation

Color image:

```text
Height × Width × 3
```

Example:

```text
720 × 1280 × 3
```

---

Grayscale image:

```text
Height × Width × 1
```

Example:

```text
720 × 1280 × 1
```

---

# Execution Flow

```text
robot.jpg
↓
cv::imread()
↓
BGR Image
↓
cv::cvtColor()
↓
Grayscale Image
↓
Display
```

---

# Why Use Grayscale?

Most computer vision algorithms do not need color information.

Grayscale images:

* Use less memory.
* Are faster to process.
* Simplify calculations.
* Improve edge detection.

---

# Computer Vision Pipeline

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
Bounding Boxes
↓
Object Detection
↓
Coordinates
↓
Robot Arm
```

---

# Robotics Perspective

Today:

```text
Color Image
↓
Grayscale
↓
Display
```

Future:

```text
Camera
↓
Grayscale
↓
Blur
↓
Edges
↓
Contours
↓
Object Detection
↓
Coordinates
↓
Robot Manipulation
```

---

# Important Concepts

### Source Image

```cpp
image
```

Input image.

---

### Destination Image

```cpp
gray_image
```

Output image.

---

### Conversion Function

```cpp
cv::cvtColor()
```

Performs image color conversion.

---

### Conversion Type

```cpp
cv::COLOR_BGR2GRAY
```

Converts BGR to grayscale.

---

# Key Takeaways

✓ Understand image channels.

✓ Understand grayscale images.

✓ Understand `cv::cvtColor()`.

✓ Understand BGR → Grayscale conversion.

✓ Understand why grayscale is important.

---

# Completed

✓ cv::cvtColor()

✓ COLOR_BGR2GRAY

✓ Channels

✓ Grayscale Images

✓ Matrix Representation