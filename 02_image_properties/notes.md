# 02 - Images

## Objective

How to:
* Obtain image dimensions.
* Determine width and height.
* Determine the number of channels.
* Determine image size.
* Understand image type.
* Understand that images are matrices.

---

# Folder Structure

```text
02_images/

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
#include <opencv2/opencv.hpp>
#include <iostream>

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
            << "Image not found."
            << std::endl;

        return -1;
    }

    // Height
    std::cout
        << "Rows: "
        << image.rows
        << std::endl;

    // Width
    std::cout
        << "Columns: "
        << image.cols
        << std::endl;

    // Number of channels
    std::cout
        << "Channels: "
        << image.channels()
        << std::endl;

    // Size
    std::cout
        << "Size: "
        << image.size()
        << std::endl;

    // Internal image type
    std::cout
        << "Type: "
        << image.type()
        << std::endl;

    cv::imshow(
        "Robot Image",
        image
    );

    cv::waitKey(0);

    cv::destroyAllWindows();

    return 0;
}
```

---

# image.rows

```cpp
image.rows
```

Returns:

```text
Height of the image
```

Example:

```text
Rows: 720
```

---

# image.cols

```cpp
image.cols
```

Returns:

```text
Width of the image
```

Example:

```text
Columns: 1280
```

---

# image.channels()

```cpp
image.channels()
```

Returns the number of channels.

RGB image:

```text
3
```

Grayscale image:

```text
1
```

RGBA image:

```text
4
```

Example:

```text
Channels: 3
```

---

# image.size()

```cpp
image.size()
```

Returns:

```text
Width × Height
```

Example:

```text
[1280 x 720]
```

---

# image.type()

```cpp
image.type()
```

Returns the internal OpenCV format.

Examples:

| Type    | Meaning         |
| ------- | --------------- |
| CV_8UC1 | Grayscale image |
| CV_8UC3 | Color image     |
| CV_8UC4 | RGBA image      |

Typical RGB image:

```text
Type: 16
```

which corresponds to:

```text
CV_8UC3
```

---

# Matrix Representation

Suppose:

```text
Width  = 1280
Height = 720
Channels = 3
```

Then:

```text
720 × 1280 × 3
```

Structure:

```text
Rows
↓
720

Columns
↓
1280

Channels
↓
3
```

---

# Important Concept

Images are matrices.

```text
Image
↓
Matrix
↓
Numbers
```

Computer vision algorithms operate on numbers, not pictures.

---

# Execution Flow

```text
robot.jpg
↓
cv::imread()
↓
cv::Mat
↓
rows
cols
channels
size
type
↓
cv::imshow()
↓
Window
```

---

# Robotics Perspective

Today:

```text
Image
↓
Rows
Columns
Channels
```

Future:

```text
Camera
↓
Image
↓
Matrix
↓
Edges
↓
Contours
↓
Bounding Boxes
↓
Coordinates
↓
Robot Arm
↓
Humanoid Robotics
```

---

# Key Takeaways

### Width

```cpp
image.cols
```

---

### Height

```cpp
image.rows
```

---

### Number of Channels

```cpp
image.channels()
```

---

### Size

```cpp
image.size()
```

---

### Internal Format

```cpp
image.type()
```

---

# Completed

✓ Understand image dimensions

✓ Understand width and height

✓ Understand channels

✓ Understand size

✓ Understand image type

✓ Understand images as matrices


