# 11B - Contour Filtering

## Objective

Learn how to:

* Calculate contour area.
* Filter out small noisy contours.
* Draw only meaningful contours.
* Understand why filtering is important in robot vision.

This lesson is placed between:

```text
11 - Contours
12 - Object Centers
```

So the sequence becomes:

```text
Contours
↓
Contour Filtering
↓
Object Centers
```

---

# Folder Structure

```text
11B_contour_filtering/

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

    // Store contours
    std::vector<std::vector<cv::Point>> contours;

    // Store hierarchy
    std::vector<cv::Vec4i> hierarchy;

    // Find contours
    cv::findContours(
        edge_image,
        contours,
        hierarchy,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    // Create copy of original image
    cv::Mat filtered_image =
        image.clone();

    // Count meaningful contours
    int meaningful_contours = 0;

    // Loop through all contours
    for (std::size_t i = 0; i < contours.size(); i++)
    {
        // Calculate contour area
        double area =
            cv::contourArea(
                contours[i]
            );

        // Print contour area
        std::cout
            << "Contour "
            << i
            << " Area: "
            << area
            << std::endl;

        // Filter small contours
        if (area > 1000)
        {
            meaningful_contours++;

            // Draw only meaningful contours
            cv::drawContours(
                filtered_image,
                contours,
                static_cast<int>(i),
                cv::Scalar(0, 255, 0),
                2
            );
        }
    }

    // Print summary
    std::cout
        << "Total contours: "
        << contours.size()
        << std::endl;

    std::cout
        << "Meaningful contours: "
        << meaningful_contours
        << std::endl;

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
        "Filtered Contours",
        filtered_image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# Why This Lesson Exists

In Lesson 11, we detected contours.

However, OpenCV may detect many small contours.

Some contours are useful:

```text
Robot body
Object
Box
Bottle
Wheel
Hand
Tool
```

Some contours are just noise:

```text
Tiny edges
Texture
Lighting marks
Background details
Small scratches
```

A robot should not treat every tiny contour as an object.

So we filter contours by area.

---

# New Function

```cpp
cv::contourArea()
```

This function calculates the area inside a contour.

Example:

```cpp
double area =
    cv::contourArea(
        contours[i]
    );
```

This means:

```text
Take one contour
↓
Calculate its area
↓
Return the area as a double
```

---

# Why double?

```cpp
double area
```

Contour area may contain decimal values.

So OpenCV returns the area as a `double`.

---

# Looping Through Contours

```cpp
for (std::size_t i = 0; i < contours.size(); i++)
```

This loops through every detected contour.

Example:

```text
Contour 0
Contour 1
Contour 2
Contour 3
...
```

Each contour is accessed using:

```cpp
contours[i]
```

---

# Printing Each Area

```cpp
std::cout
    << "Contour "
    << i
    << " Area: "
    << area
    << std::endl;
```

This helps us understand how large each contour is.

Example output:

```text
Contour 0 Area: 35.5
Contour 1 Area: 1240
Contour 2 Area: 78
Contour 3 Area: 4520
```

---

# Area Filtering

```cpp
if (area > 1000)
```

This means:

```text
Only keep contours with area greater than 1000.
```

Small contours are ignored.

---

# Threshold Meaning

Lower threshold:

```text
More contours accepted
More noise
```

Higher threshold:

```text
Fewer contours accepted
Cleaner result
May remove useful objects
```

Example:

```cpp
if (area > 500)
```

More contours are kept.

```cpp
if (area > 5000)
```

Only large contours are kept.

---

# Drawing Only Meaningful Contours

```cpp
cv::drawContours(
    filtered_image,
    contours,
    static_cast<int>(i),
    cv::Scalar(0, 255, 0),
    2
);
```

This draws only the current contour that passed the area filter.

---

# Why static_cast<int>(i)?

```cpp
static_cast<int>(i)
```

The loop variable `i` is:

```cpp
std::size_t
```

But `cv::drawContours()` expects the contour index to be an `int`.

So we convert:

```text
std::size_t
↓
int
```

This is safer and clearer than relying on automatic conversion.

---

# Counting Meaningful Contours

```cpp
int meaningful_contours = 0;
```

This stores how many contours pass the area filter.

When a contour passes:

```cpp
meaningful_contours++;
```

At the end, we print:

```cpp
std::cout
    << "Meaningful contours: "
    << meaningful_contours
    << std::endl;
```

---

# Total Contours vs Meaningful Contours

```cpp
std::cout
    << "Total contours: "
    << contours.size()
    << std::endl;
```

This prints all detected contours.

```cpp
std::cout
    << "Meaningful contours: "
    << meaningful_contours
    << std::endl;
```

This prints only contours that passed the filter.

Example:

```text
Total contours: 85
Meaningful contours: 4
```

This means:

```text
OpenCV detected 85 contours.
Only 4 were large enough to be useful.
```

---

# clone()

```cpp
cv::Mat filtered_image =
    image.clone();
```

This creates a copy of the original image.

Drawing functions modify the image directly.

So instead of drawing on the original image, we draw on the copy.

```text
image           = original image
filtered_image  = image with filtered contours drawn
```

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
All Contours
↓
cv::contourArea()
↓
Filter Small Contours
↓
Draw Large Contours
↓
Display
```

---

# Why Filtering Matters

Without filtering:

```text
Robot sees everything
↓
Tiny edges
Background noise
False objects
```

With filtering:

```text
Robot ignores small noise
↓
Focuses on useful objects
```

A robot arm should not chase every tiny edge.

It should focus on real objects.

---

# Robotics Perspective

Before filtering:

```text
Camera
↓
Edges
↓
Too many contours
```

After filtering:

```text
Camera
↓
Edges
↓
Contours
↓
Useful objects only
```

This is important before calculating object centers.

---

# Link to Lesson 12

Lesson 12 uses object centers.

But before calculating centers, we should remove small noise.

That is why this lesson is useful.

```text
All contours
↓
Filter by area
↓
Useful contours
↓
Calculate center
```

---

# Similar Idea in YOLO

In this lesson:

```text
Contour area > 1000
```

In YOLO later:

```text
Confidence score > 0.5
```

Both are filtering methods.

They remove weak or unimportant detections.

---

# Program Requirements

Display:

```text
Original
Edges
Filtered Contours
```

Print:

```text
Each contour area
Total contours
Meaningful contours
```

---

# Key Takeaways

✓ Understand contour area.

✓ Understand `cv::contourArea()`.

✓ Understand filtering.

✓ Understand why small contours can be noise.

✓ Understand why area filtering helps robot vision.

✓ Prepare useful contours for object center detection.

---

# Completed

✓ contourArea()

✓ area filtering

✓ meaningful contours

✓ noise reduction

✓ filtered drawing
