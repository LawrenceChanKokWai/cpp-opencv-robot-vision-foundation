# 13 - Bounding Boxes

## Objective

Learn how to:

* Create a bounding box around a detected object.
* Use `cv::boundingRect()`.
* Draw bounding boxes using `cv::rectangle()`.
* Add object labels using `cv::putText()`.
* Understand why bounding boxes are important in robot vision and YOLO.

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
13_bounding_boxes/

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
    cv::Mat box_image =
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
            // Create bounding rectangle around contour
            cv::Rect box =
                cv::boundingRect(
                    contours[i]
                );

            // Draw bounding box in green
            cv::rectangle(
                box_image,
                box,
                cv::Scalar(0, 255, 0),
                2
            );

            // Draw label above the box
            cv::putText(
                box_image,
                "Object",
                cv::Point(box.x, box.y - 10),
                cv::FONT_HERSHEY_SIMPLEX,
                0.8,
                cv::Scalar(0, 255, 0),
                2
            );

            // Print bounding box information
            std::cout
                << "Object "
                << i
                << " box: x="
                << box.x
                << ", y="
                << box.y
                << ", width="
                << box.width
                << ", height="
                << box.height
                << std::endl;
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
        "Bounding Boxes",
        box_image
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
Bounding Box
↓
Object Region
```

---

# What Is a Bounding Box?

A bounding box is a rectangle that surrounds an object.

It gives information about the object region:

```text
x position
y position
width
height
```

Example:

```text
Object box: x=120, y=80, width=300, height=200
```

This means:

```text
Top-left corner = (120, 80)
Width           = 300 pixels
Height          = 200 pixels
```

---

# New Function

```cpp
cv::boundingRect()
```

Example:

```cpp
cv::Rect box =
    cv::boundingRect(
        contours[i]
    );
```

This creates the smallest upright rectangle that surrounds the contour.

---

# What Is cv::Rect?

```cpp
cv::Rect box;
```

A `cv::Rect` stores rectangle information.

It contains:

```cpp
box.x
box.y
box.width
box.height
```

Meaning:

```text
box.x      = left position of the box
box.y      = top position of the box
box.width  = width of the box
box.height = height of the box
```

---

# Drawing the Bounding Box

```cpp
cv::rectangle(
    box_image,
    box,
    cv::Scalar(0, 255, 0),
    2
);
```

Parameter meaning:

```text
box_image              image to draw on
box                    rectangle information
cv::Scalar(0,255,0)    green color
2                      line thickness
```

Previously, rectangles were drawn using two points:

```cpp
cv::Point(x1, y1)
cv::Point(x2, y2)
```

Now the rectangle can be drawn directly using:

```cpp
cv::Rect
```

---

# Drawing the Label

```cpp
cv::putText(
    box_image,
    "Object",
    cv::Point(box.x, box.y - 10),
    cv::FONT_HERSHEY_SIMPLEX,
    0.8,
    cv::Scalar(0, 255, 0),
    2
);
```

This writes `"Object"` above the bounding box.

```text
box.x       = same left position as the box
box.y - 10  = slightly above the box
```

---

# Why Area Filtering Still Matters

```cpp
if (area > 1000)
```

This prevents the program from drawing boxes around tiny noisy contours.

Without area filtering:

```text
Tiny noise
↓
Small contour
↓
Unwanted bounding box
```

With area filtering:

```text
Useful contour
↓
Bounding box
↓
Cleaner object detection
```

---

# Why Use image.clone()?

```cpp
cv::Mat box_image =
    image.clone();
```

Drawing functions modify the image directly.

So instead of drawing on the original image, we create a copy.

```text
image      = original image
box_image  = image with bounding boxes drawn
```

This is a professional habit.

---

# Example Output

```text
Object 3 box: x=120, y=80, width=300, height=200
Object 7 box: x=450, y=210, width=180, height=140
Object 9 box: x=720, y=330, width=90, height=160
```

Each output describes one detected object region.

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
cv::boundingRect()
↓
cv::rectangle()
↓
cv::putText()
↓
Display Result
```

---

# Robotics Perspective

Before this lesson:

```text
Robot knows object center.
```

After this lesson:

```text
Robot knows object region.
```

A bounding box tells the robot:

```text
Where the object starts
How wide the object is
How tall the object is
Which image region contains the object
```

This is useful for:

* Object tracking.
* Object cropping.
* Robot targeting.
* Pick-and-place vision.
* Object detection display.

---

# Link to YOLO

This lesson is important before YOLO.

Today:

```text
Contour
↓
cv::boundingRect()
↓
Bounding Box
```

Later:

```text
YOLO
↓
Class Name
↓
Confidence Score
↓
Bounding Box
```

YOLO also returns values similar to:

```text
x
y
width
height
```

So this lesson prepares you to understand how YOLO displays detected objects.

---

# Key Takeaways

✓ Understand bounding boxes.

✓ Understand `cv::boundingRect()`.

✓ Understand `cv::Rect`.

✓ Understand `box.x`, `box.y`, `box.width`, and `box.height`.

✓ Understand why bounding boxes are important for robot vision.

✓ Understand the link between contour-based detection and YOLO.

---

# Completed

✓ boundingRect()

✓ Rect

✓ rectangle()

✓ putText()

✓ bounding box coordinates

✓ object region extraction
