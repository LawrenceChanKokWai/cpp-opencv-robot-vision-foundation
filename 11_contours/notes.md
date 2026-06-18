# Lesson 11 - Contours

## Objective

Learn how to:

* Find object outlines.
* Store contours.
* Draw contours.
* Count detected contours.
* Understand how contours help robots identify object shapes.

---

# Folder Structure

```text
11_contours/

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
#include <vector>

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

    // Store detected contours
    std::vector<std::vector<cv::Point>> contours;

    // Store contour hierarchy
    std::vector<cv::Vec4i> hierarchy;

    // Find contours
    cv::findContours(
        edge_image,
        contours,
        hierarchy,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    // Print number of contours
    std::cout
        << "Number of contours: "
        << contours.size()
        << std::endl;

    // Create a copy of original image
    cv::Mat contour_image =
        image.clone();

    // Draw all contours
    cv::drawContours(
        contour_image,
        contours,
        -1,
        cv::Scalar(0, 255, 0),
        2
    );

    // Display images
    cv::imshow(
        "Original",
        image
    );

    cv::imshow(
        "Edges",
        edge_image
    );

    cv::imshow(
        "Contours",
        contour_image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# What Is a Contour?

A contour is an outline of a shape or object.

Example:

```text
Object
↓
Edge
↓
Contour
↓
Shape boundary
```

A robot can use contours to understand:

```text
Where is the object?
How big is the object?
What shape is the object?
Can the robot grab it?
```

---

# Why Include vector?

```cpp
#include <vector>
```

Contours are stored using C++ vectors.

One contour contains many points.

Many contours contain many groups of points.

---

# Contour Data Type

```cpp
std::vector<std::vector<cv::Point>> contours;
```

This means:

```text
contours
│
├── contour 1
│   ├── point 1
│   ├── point 2
│   └── point 3
│
├── contour 2
│   ├── point 1
│   ├── point 2
│   └── point 3
│
└── contour 3
    ├── point 1
    ├── point 2
    └── point 3
```

Each `cv::Point` stores:

```cpp
cv::Point(
    x,
    y
);
```

---

# Hierarchy

```cpp
std::vector<cv::Vec4i> hierarchy;
```

Hierarchy stores contour relationship information.

It can describe:

* Previous contour.
* Next contour.
* Parent contour.
* Child contour.

For now, we mainly focus on the contours themselves.

---

# findContours()

```cpp
cv::findContours(
    edge_image,
    contours,
    hierarchy,
    cv::RETR_EXTERNAL,
    cv::CHAIN_APPROX_SIMPLE
);
```

Finds contours from an edge image.

---

## Parameter 1 - Source Image

```cpp
edge_image
```

Input image.

Usually this comes from:

```cpp
cv::Canny()
```

---

## Parameter 2 - Contours

```cpp
contours
```

OpenCV fills this vector with detected contours.

---

## Parameter 3 - Hierarchy

```cpp
hierarchy
```

Stores contour relationships.

---

## Parameter 4 - Retrieval Mode

```cpp
cv::RETR_EXTERNAL
```

Finds only the outer contours.

This is useful when we only care about the main object boundary.

---

## Parameter 5 - Approximation Method

```cpp
cv::CHAIN_APPROX_SIMPLE
```

Compresses contour points to save memory.

Instead of storing every single boundary point, OpenCV stores only the important points.

---

# clone()

```cpp
cv::Mat contour_image =
    image.clone();
```

Creates a copy of the original image.

This is important because drawing functions modify the image directly.

Using `clone()` gives us:

```text
image          = original image
contour_image  = image with contours drawn
```

This is a professional habit.

---

# drawContours()

```cpp
cv::drawContours(
    contour_image,
    contours,
    -1,
    cv::Scalar(0, 255, 0),
    2
);
```

Draws contours on an image.

---

## Parameter 1 - Image

```cpp
contour_image
```

Image to draw on.

---

## Parameter 2 - Contours

```cpp
contours
```

The detected contours.

---

## Parameter 3 - Contour Index

```cpp
-1
```

Means:

```text
Draw all contours.
```

If you use:

```cpp
0
```

it draws only the first contour.

---

## Parameter 4 - Color

```cpp
cv::Scalar(
    0,
    255,
    0
);
```

Green color in OpenCV BGR format.

---

## Parameter 5 - Thickness

```cpp
2
```

Line thickness.

---

# Number of Contours

```cpp
std::cout
    << "Number of contours: "
    << contours.size()
    << std::endl;
```

This prints how many contours were detected.

Example output:

```text
Number of contours: 24
```

The number depends on:

* Image content.
* Blur strength.
* Canny thresholds.
* Noise level.
* Lighting.
* Object shape.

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
cv::findContours()
↓
Contours
↓
cv::drawContours()
↓
Contour Image
↓
Display
```

---

# Why Contours Matter

Contours help convert raw image pixels into useful object information.

Before contours:

```text
Pixels only
```

After contours:

```text
Object outlines
Shape boundaries
Countable objects
```

---

# Robotics Perspective

Today:

```text
Image
↓
Edges
↓
Contours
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
Object Area
↓
Object Center
↓
Bounding Box
↓
Coordinates
↓
Robot Arm
```

Contours help the robot answer:

```text
Where is the object?
How large is the object?
What is the object shape?
Where should the robot move?
```

---

# Important Pipeline

```text
Grayscale
↓
Blur
↓
Canny
↓
Contours
```

Do not skip blur too early.

Without blur:

```text
Noise
↓
False Edges
↓
Too Many Contours
```

With blur:

```text
Noise Reduction
↓
Cleaner Edges
↓
Cleaner Contours
```

---

# Assignment 11

Create a program that displays:

```text
Original
Grayscale
Edges
Contours
```

Also print:

```text
Number of contours:
```

Then experiment with these Canny thresholds:

```cpp
50, 100

100, 200

150, 300
```

Observe:

* Which threshold gives the most contours?
* Which threshold gives the cleanest contours?
* Which threshold removes too much detail?

---

# Key Takeaways

✓ Understand contours.

✓ Understand `std::vector<std::vector<cv::Point>>`.

✓ Understand `cv::findContours()`.

✓ Understand `cv::drawContours()`.

✓ Understand `image.clone()`.

✓ Understand why contours are important for robot vision.

---

# Completed

✓ findContours()

✓ drawContours()

✓ Contour storage

✓ Contour hierarchy

✓ Contour drawing

✓ Contour counting