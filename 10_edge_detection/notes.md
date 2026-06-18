# Lesson 10 - Edge Detection

## Objective

Learn how to:

* Detect edges.
* Extract object boundaries.
* Understand the importance of edge detection.
* Prepare images for contour detection.

---

# Folder Structure

```text
10_edge_detection/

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

    // Convert to grayscale
    cv::Mat gray_image;

    cv::cvtColor(
        image,
        gray_image,
        cv::COLOR_BGR2GRAY
    );

    // Blur image
    cv::Mat blurred_image;

    cv::GaussianBlur(
        gray_image,
        blurred_image,
        cv::Size(7, 7),
        0
    );

    // Detect edges
    cv::Mat edge_image;

    cv::Canny(
        blurred_image,
        edge_image,
        100,
        200
    );

    // Display images
    cv::imshow(
        "Original",
        image
    );

    cv::imshow(
        "Gray",
        gray_image
    );

    cv::imshow(
        "Blur",
        blurred_image
    );

    cv::imshow(
        "Edges",
        edge_image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# Canny Edge Detection

```cpp
cv::Canny(
    source,
    destination,
    lowerThreshold,
    upperThreshold
);
```

Detects object boundaries.

---

# Source

```cpp
blurred_image
```

Input image.

---

# Destination

```cpp
edge_image
```

Stores detected edges.

---

# Lower Threshold

```cpp
100
```

Controls weak edge detection.

Smaller values:

```text
More edges
More noise
```

Larger values:

```text
Fewer edges
Cleaner image
```

---

# Upper Threshold

```cpp
200
```

Controls strong edge detection.

---

# Execution Flow

```text
robot.jpg
↓
cv::imread()
↓
Color Image
↓
cv::cvtColor()
↓
Grayscale Image
↓
cv::GaussianBlur()
↓
Blurred Image
↓
cv::Canny()
↓
Edge Image
↓
Display
```

---

# Why Blur First?

Without blur:

```text
Noise
↓
False Edges
```

With blur:

```text
Noise Reduction
↓
Cleaner Edges
```

Therefore:

```text
Image
↓
Grayscale
↓
Blur
↓
Edge Detection
```

is a common computer vision pipeline.

---

# Why Edge Detection?

Robots usually recognize:

```text
Edges
↓
Shapes
↓
Contours
↓
Objects
```

rather than directly recognizing color images.

---

# Example

Bottle:

```text
Bottle
↓
Outline
↓
Contour
↓
Center
↓
Coordinates
↓
Robot Arm
```

---

# Threshold Effects

### 50, 100

```cpp
cv::Canny(
    blurred_image,
    edge_image,
    50,
    100
);
```

Produces:

```text
More edges
More noise
```

---

### 100, 200

```cpp
cv::Canny(
    blurred_image,
    edge_image,
    100,
    200
);
```

Balanced edge detection.

---

### 150, 300

```cpp
cv::Canny(
    blurred_image,
    edge_image,
    150,
    300
);
```

Produces:

```text
Cleaner image
Fewer edges
```

---

# Matrix Perspective

Computer vision is a series of matrix transformations:

```text
Matrix
↓
Grayscale
↓
Blur
↓
Edge Detection
↓
Contours
↓
Objects
```

---

# Robotics Perspective

Today:

```text
Image
↓
Edge Detection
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
Bounding Boxes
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
blurred_image
```

Input image.

---

### Destination Image

```cpp
edge_image
```

Output image.

---

### Edge Detector

```cpp
cv::Canny()
```

Detects object boundaries.

---

### Thresholds

```cpp
100
200
```

Determine edge sensitivity.

---

# Key Takeaways

✓ Understand edge detection.

✓ Understand Canny edge detector.

✓ Understand threshold values.

✓ Understand why blur is necessary.

✓ Understand the image processing pipeline.
