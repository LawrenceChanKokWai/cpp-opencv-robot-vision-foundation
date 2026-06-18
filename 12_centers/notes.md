# 12 - Object Centers

## Objective

Learn how to:

* Calculate the center point of a detected object.
* Use contour filtering to remove small noise.
* Use `cv::moments()` to calculate object center coordinates.
* Draw the object center on the image.
* Understand why object centers are important in robotics.

---

# Correct Lesson Sequence

```text
Lesson 11  - Contours
Lesson 11B - Contour Filtering
Lesson 12  - Object Centers
Lesson 13  - Bounding Boxes
```

---

# Folder Structure

```text
12_centers/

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
    // Read image from images folder
    cv::Mat image =
        cv::imread("../images/robot.jpg");

    // Check whether image was loaded successfully
    if (image.empty())
    {
        std::cout
            << "Image Not Found"
            << std::endl;

        return -1;
    }

    // Convert original image to grayscale
    cv::Mat gray_image;

    cv::cvtColor(
        image,
        gray_image,
        cv::COLOR_BGR2GRAY
    );

    // Blur grayscale image to reduce noise
    cv::Mat blurred_image;

    cv::GaussianBlur(
        gray_image,
        blurred_image,
        cv::Size(7, 7),
        0
    );

    // Detect edges using Canny
    cv::Mat edge_image;

    cv::Canny(
        blurred_image,
        edge_image,
        100,
        200
    );

    // Store all detected contours
    std::vector<std::vector<cv::Point>> contours;

    // Store contour hierarchy information
    std::vector<cv::Vec4i> hierarchy;

    // Find contours from the edge image
    cv::findContours(
        edge_image,
        contours,
        hierarchy,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    // Create a copy of original image for drawing
    cv::Mat center_image =
        image.clone();

    // Loop through every contour
    for (std::size_t i = 0; i < contours.size(); i++)
    {
        // Calculate area of current contour
        double area =
            cv::contourArea(
                contours[i]
            );

        // Ignore small noisy contours
        if (area > 1000)
        {
            // Calculate moments of current contour
            cv::Moments moment =
                cv::moments(
                    contours[i]
                );

            // Prevent division by zero
            if (moment.m00 != 0)
            {
                // Calculate center x-coordinate
                int center_x =
                    static_cast<int>(
                        moment.m10 / moment.m00
                    );

                // Calculate center y-coordinate
                int center_y =
                    static_cast<int>(
                        moment.m01 / moment.m00
                    );

                // Draw the contour in green
                cv::drawContours(
                    center_image,
                    contours,
                    static_cast<int>(i),
                    cv::Scalar(0, 255, 0),
                    2
                );

                // Draw center point in red
                cv::circle(
                    center_image,
                    cv::Point(center_x, center_y),
                    6,
                    cv::Scalar(0, 0, 255),
                    -1
                );

                // Print center coordinate
                std::cout
                    << "Contour "
                    << i
                    << " center: ("
                    << center_x
                    << ", "
                    << center_y
                    << ")"
                    << std::endl;
            }
        }
    }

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
        "Object Centers",
        center_image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# Main Pipeline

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
Filter by Area
↓
Moments
↓
Object Center
```

---

# What Is an Object Center?

An object center is the middle point of a detected object.

It is represented as:

```text
(x, y)
```

Example:

```text
Object center = (420, 260)
```

This means:

```text
x = 420
y = 260
```

on the image.

---

# Why Object Centers Matter

A robot needs coordinates before it can move toward an object.

Before this lesson:

```text
Robot can detect object outlines.
```

After this lesson:

```text
Robot can estimate object position.
```

Future robotics flow:

```text
Object Center
↓
Image Coordinate
↓
Camera Coordinate
↓
Robot Coordinate
↓
Robot Arm Movement
```

---

# Important Function

```cpp
cv::moments()
```

This function calculates mathematical information about a contour.

Example:

```cpp
cv::Moments moment =
    cv::moments(
        contours[i]
    );
```

We use this information to calculate the center point of the contour.

---

# Center Formula

```cpp
center_x = moment.m10 / moment.m00;
center_y = moment.m01 / moment.m00;
```

Meaning:

```text
m00 = contour area
m10 = x-direction moment
m01 = y-direction moment
```

Therefore:

```text
center_x = m10 / m00
center_y = m01 / m00
```

---

# Why Check moment.m00?

```cpp
if (moment.m00 != 0)
```

This prevents division by zero.

This calculation is dangerous if `moment.m00` is zero:

```cpp
moment.m10 / moment.m00
```

Professional code should always protect against division by zero.

---

# Why Use contourArea()?

```cpp
double area =
    cv::contourArea(
        contours[i]
    );
```

This calculates the area of the contour.

Then we use:

```cpp
if (area > 1000)
```

This means:

```text
Only process contours with area greater than 1000.
```

This removes small noisy contours.

---

# Why Filter Small Contours?

Camera images often contain noise.

Without filtering:

```text
Tiny edge
↓
Small contour
↓
False object center
```

With filtering:

```text
Small contour ignored
↓
Useful contour kept
↓
Useful object center calculated
```

---

# Drawing the Contour

```cpp
cv::drawContours(
    center_image,
    contours,
    static_cast<int>(i),
    cv::Scalar(0, 255, 0),
    2
);
```

This draws the detected contour in green.

Color:

```cpp
cv::Scalar(0, 255, 0)
```

OpenCV uses BGR format, so this means green.

---

# Drawing the Center Point

```cpp
cv::circle(
    center_image,
    cv::Point(center_x, center_y),
    6,
    cv::Scalar(0, 0, 255),
    -1
);
```

Parameter meaning:

```text
center_image              image to draw on
cv::Point(center_x, y)    center location
6                         circle radius
cv::Scalar(0,0,255)       red color
-1                        filled circle
```

The value:

```cpp
-1
```

means the circle is filled.

---

# Why Use static_cast<int>(i)?

```cpp
static_cast<int>(i)
```

The loop variable `i` is:

```cpp
std::size_t
```

But `cv::drawContours()` expects the contour index as:

```cpp
int
```

So we convert it safely:

```text
std::size_t
↓
int
```

---

# Example Output

```text
Contour 3 center: (420, 215)
Contour 7 center: (612, 390)
Contour 12 center: (830, 455)
```

Each result represents the center coordinate of a detected object or shape.

---

# Full Execution Flow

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
cv::contourArea()
↓
Filter Small Contours
↓
cv::moments()
↓
Calculate Center X and Center Y
↓
cv::drawContours()
↓
cv::circle()
↓
Display Result
```

---

# Robotics Perspective

This lesson is a major step in robot vision.

The robot is moving from:

```text
Seeing object boundaries
```

to:

```text
Estimating object location
```

That object location can later be used for:

* Object tracking.
* Robot arm movement.
* Pick-and-place tasks.
* Camera-based control.
* Visual servoing.

---

# Key Takeaways

✓ Understand object centers.

✓ Understand `cv::moments()`.

✓ Understand `moment.m00`, `moment.m10`, and `moment.m01`.

✓ Understand center coordinate calculation.

✓ Understand why area filtering is useful.

✓ Understand why robot vision needs coordinates.

---

# Completed

✓ contourArea()

✓ moments()

✓ center x

✓ center y

✓ drawContours()

✓ circle()

✓ coordinate extraction
