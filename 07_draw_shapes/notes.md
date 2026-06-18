# 7 - Drawing

## Objective

Learn how to:

* Draw lines.
* Draw rectangles.
* Draw circles.
* Draw text.
* Understand how annotations are added to images.

---

# Folder Structure

```text
07_draw/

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

    // Draw line
    cv::line(
        image,
        cv::Point(50, 50),
        cv::Point(300, 300),
        cv::Scalar(0, 0, 255),
        3
    );

    // Draw rectangle
    cv::rectangle(
        image,
        cv::Point(400, 100),
        cv::Point(700, 400),
        cv::Scalar(0, 255, 0),
        3
    );

    // Draw circle
    cv::circle(
        image,
        cv::Point(900, 300),
        100,
        cv::Scalar(255, 0, 0),
        3
    );

    // Draw text
    cv::putText(
        image,
        "Robot",
        cv::Point(50, 500),
        cv::FONT_HERSHEY_SIMPLEX,
        2,
        cv::Scalar(255, 255, 255),
        3
    );

    // Display image
    cv::imshow(
        "Drawing",
        image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# BGR Color System

OpenCV uses:

```text
Blue
Green
Red
```

instead of:

```text
Red
Green
Blue
```

---

## Red

```cpp
cv::Scalar(
    0,
    0,
    255
);
```

---

## Green

```cpp
cv::Scalar(
    0,
    255,
    0
);
```

---

## Blue

```cpp
cv::Scalar(
    255,
    0,
    0
);
```

---

## White

```cpp
cv::Scalar(
    255,
    255,
    255
);
```

---

# line()

```cpp
cv::line(
    image,
    startPoint,
    endPoint,
    color,
    thickness
);
```

Example:

```cpp
cv::line(
    image,
    cv::Point(50,50),
    cv::Point(300,300),
    cv::Scalar(0,0,255),
    3
);
```

Draws a line between two points.

---

# rectangle()

```cpp
cv::rectangle(
    image,
    topLeft,
    bottomRight,
    color,
    thickness
);
```

Example:

```cpp
cv::rectangle(
    image,
    cv::Point(400,100),
    cv::Point(700,400),
    cv::Scalar(0,255,0),
    3
);
```

Draws a rectangle.

---

# circle()

```cpp
cv::circle(
    image,
    center,
    radius,
    color,
    thickness
);
```

Example:

```cpp
cv::circle(
    image,
    cv::Point(900,300),
    100,
    cv::Scalar(255,0,0),
    3
);
```

Draws a circle.

---

# putText()

```cpp
cv::putText(
    image,
    text,
    position,
    font,
    scale,
    color,
    thickness
);
```

Example:

```cpp
cv::putText(
    image,
    "Robot",
    cv::Point(50,500),
    cv::FONT_HERSHEY_SIMPLEX,
    2,
    cv::Scalar(255,255,255),
    3
);
```

Adds text onto the image.

---

# Execution Flow

```text
Image
↓
line()
↓
rectangle()
↓
circle()
↓
putText()
↓
Display
```

---

# Why Is This Important?

Object detection systems such as YOLO use:

```cpp
cv::rectangle()

cv::putText()
```

to draw:

* Bounding boxes.
* Class labels.
* Confidence scores.

Example:

```text
Person

+-------------+
|             |
|   Person    |
|             |
+-------------+
```

---

# Robotics Perspective

Today:

```text
Image
↓
Draw
↓
Display
```

Future:

```text
Camera
↓
Object Detection
↓
Bounding Box
↓
Confidence
↓
Coordinates
↓
Robot Arm
```

---

# Important Concepts

### Point

```cpp
cv::Point(
    x,
    y
);
```

Represents a coordinate.

---

### Color

```cpp
cv::Scalar(
    blue,
    green,
    red
);
```

Represents a BGR color.

---

### Thickness

```cpp
3
```

Represents line thickness.

---

# Key Takeaways

✓ Understand BGR color system

✓ Draw lines

✓ Draw rectangles

✓ Draw circles

✓ Draw text

✓ Understand annotation

---

# Completed

✓ line()

✓ rectangle()

✓ circle()

✓ putText()

✓ Point

✓ Scalar

✓ Annotation

