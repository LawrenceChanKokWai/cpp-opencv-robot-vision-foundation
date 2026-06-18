# Lesson 9 - Blur

## Objective

Learn how to:

* Apply Gaussian blur.
* Reduce image noise.
* Smooth images.
* Prepare images for edge detection.

---

# Folder Structure

```text
09_blur/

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

    // Apply Gaussian blur
    cv::Mat blurred_image;

    cv::GaussianBlur(
        gray_image,
        blurred_image,
        cv::Size(7, 7),
        0
    );

    // Display images
    cv::imshow(
        "Original",
        image
    );

    cv::imshow(
        "Grayscale",
        gray_image
    );

    cv::imshow(
        "Blurred",
        blurred_image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# Gaussian Blur

```cpp
cv::GaussianBlur(
    source,
    destination,
    kernelSize,
    sigma
);
```

Smooths the image and reduces noise.

---

# Source

```cpp
gray_image
```

Input image.

---

# Destination

```cpp
blurred_image
```

Output image.

---

# Kernel Size

```cpp
cv::Size(
    7,
    7
);
```

Represents a:

```text
7 × 7
```

pixel neighborhood.

---

Common sizes:

```cpp
cv::Size(3,3)

cv::Size(5,5)

cv::Size(7,7)

cv::Size(15,15)
```

---

# Sigma

```cpp
0
```

Means OpenCV automatically computes the Gaussian sigma.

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
Display
```

---

# Why Blur?

Real-world images contain noise.

Noise produces false edges.

Blur helps:

* Reduce noise.
* Smooth image details.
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

# Effect of Kernel Size

### 3 × 3

Small blur.

Retains most details.

---

### 7 × 7

Moderate blur.

Good balance.

---

### 15 × 15

Strong blur.

May remove important details.

---

# Matrix Representation

```text
Original Matrix
↓
Gaussian Filter
↓
Smoothed Matrix
```

Blur is another matrix transformation.

---

# Robotics Perspective

Today:

```text
Color Image
↓
Grayscale
↓
Blur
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
Edge Detection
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
gray_image
```

Input image.

---

### Destination Image

```cpp
blurred_image
```

Output image.

---

### Blur Function

```cpp
cv::GaussianBlur()
```

Applies Gaussian smoothing.

---

### Kernel

```cpp
cv::Size(
    width,
    height
);
```

Defines the neighborhood used during filtering.

---

### Sigma

```cpp
0
```

Lets OpenCV compute the standard deviation automatically.

---

# Key Takeaways

✓ Understand Gaussian blur.

✓ Understand image smoothing.

✓ Understand kernel size.

✓ Understand noise reduction.

✓ Prepare images for edge detection.

---

# Completed

✓ cv::GaussianBlur()

✓ Kernel Size

✓ Sigma

✓ Noise Reduction

✓ Smoothed Image