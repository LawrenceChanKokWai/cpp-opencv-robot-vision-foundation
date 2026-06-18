# C++ OpenCV Robot Vision Foundation

This project documents my foundation in computer vision using **C++20**, **OpenCV**, and **CMake**.

The goal is to build the core image-processing skills needed for robot perception, object detection, real-time camera tracking, and eventually robot manipulation.

---

## Project Objective

This project focuses on static image processing using OpenCV in C++.

The pipeline progresses from basic image loading to object detection fundamentals:

```text
Read Image
↓
Image Properties
↓
Resize / Crop / Flip / Rotate
↓
Drawing Annotations
↓
Grayscale Conversion
↓
Gaussian Blur
↓
Canny Edge Detection
↓
Contours
↓
Contour Filtering
↓
Object Centers
↓
Bounding Boxes
↓
Color Detection
↓
Color Detection + Contours
```

---

## What This Project Matters

Robot vision is not only about displaying images.

A robot needs to extract useful information from visual input, such as:

* Object outlines
* Object regions
* Object centers
* Bounding boxes
* Color-based targets
* Image coordinates

This project builds the foundation for moving from raw pixels to meaningful object information.

---

## Technologies Used

* C++20
* OpenCV
* CMake
* Git

---

## Project Structure

```text
computer_vision/
├── 01_read_image/
├── 02_image_properties/
├── 03_resize/
├── 04_crop/
├── 05_flip/
├── 06_rotate/
├── 07_draw_shapes/
├── 08_grayscale/
├── 09_blur/
├── 10_edge_detection/
├── 11_contours/
├── 11B_contour_filtering/
├── 12_centers/
├── 13_bounding_boxes/
├── 14_color_detection/
├── 15_color_detection_contours/
├── results/
├── README.md
└── .gitignore
```

---

## Contents

| Lesson | Topic                      | Main Concept                                          |
| ------ | -------------------------- | ----------------------------------------------------- |
| 01     | Read Image                 | Load and display an image using OpenCV                |
| 02     | Image Properties           | Read width, height, channels, size, and type          |
| 03     | Resize                     | Resize an image to fixed dimensions                   |
| 04     | Crop                       | Extract a region of interest using `cv::Rect`         |
| 05     | Flip                       | Flip images horizontally, vertically, and both        |
| 06     | Rotate                     | Rotate images by 90°, 180°, and 270°                  |
| 07     | Drawing Shapes             | Draw lines, rectangles, circles, and text             |
| 08     | Grayscale                  | Convert BGR images to grayscale                       |
| 09     | Blur                       | Apply Gaussian blur to reduce noise                   |
| 10     | Edge Detection             | Detect edges using Canny                              |
| 11     | Contours                   | Find and draw object outlines                         |
| 11B    | Contour Filtering          | Filter small contours using area                      |
| 12     | Object Centers             | Calculate object center coordinates using moments     |
| 13     | Bounding Boxes             | Draw object regions using bounding rectangles         |
| 14     | Color Detection            | Detect selected colors using HSV masks                |
| 15     | Color Detection + Contours | Combine color detection, contours, boxes, and centers |

---

## Core Computer Vision Pipeline

```text
Image
↓
Preprocessing
↓
Edge Detection
↓
Contours
↓
Object Filtering
↓
Object Center
↓
Bounding Box
↓
Coordinates
```

---

## Key OpenCV Concepts Learned

### Image Representation

* `cv::Mat`
* `image.rows`
* `image.cols`
* `image.channels()`
* `image.size()`
* `image.type()`

### Image Input and Display

* `cv::imread()`
* `cv::imshow()`
* `cv::waitKey()`
* `cv::destroyAllWindows()`

### Image Transformation

* `cv::resize()`
* `cv::Rect`
* `cv::flip()`
* `cv::rotate()`

### Drawing and Annotation

* `cv::line()`
* `cv::rectangle()`
* `cv::circle()`
* `cv::putText()`
* `cv::Point`
* `cv::Scalar`

### Image Processing

* `cv::cvtColor()`
* `cv::COLOR_BGR2GRAY`
* `cv::COLOR_BGR2HSV`
* `cv::GaussianBlur()`
* `cv::Canny()`

### Contours and Object Geometry

* `cv::findContours()`
* `cv::drawContours()`
* `cv::contourArea()`
* `cv::moments()`
* `cv::boundingRect()`

### Color Detection

* `cv::inRange()`
* `cv::bitwise_and()`
* HSV color ranges
* Binary masks

---

## Example Build Command

Each lesson can be built independently.

Example using Lesson 13:

```bash
cd 13_bounding_boxes
mkdir build
cd build
cmake ..
make
./app
```

If the build folder already exists:

```bash
rm -rf build
mkdir build
cd build
cmake ..
make
./app
```

---

## Example CMakeLists.txt

Each subject uses a simple CMake structure:

```cmake
cmake_minimum_required(VERSION 3.20)

project(OpenCVLesson)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(app main.cpp)

target_link_libraries(app PRIVATE ${OpenCV_LIBS})
```

---

## Robotics Relevance

This project builds a foundation for robot vision.

A robot vision system needs to move from raw camera data to useful object information:

```text
Camera / Image
↓
Image Processing
↓
Edges
↓
Contours
↓
Object Region
↓
Object Center
↓
Image Coordinates
↓
Robot Coordinates
↓
Robot Action
```

The most important robotics subjects in this milestone are:

* **Object Centers**
* **Bounding Boxes**
* **Color Detection + Contours**

These allow a vision system to estimate where an object is located in the image.

---

## Object Center Detection

Object centers are calculated using image moments:

```cpp
cv::Moments moment = cv::moments(contours[i]);

int center_x = static_cast<int>(moment.m10 / moment.m00);
int center_y = static_cast<int>(moment.m01 / moment.m00);
```

This gives the object position as:

```text
(center_x, center_y)
```

This is important because robots need coordinates before they can move toward or interact with an object.

---

## Bounding Box Detection

Bounding boxes are created using:

```cpp
cv::Rect box = cv::boundingRect(contours[i]);
```

A bounding box gives:

```text
x position
y position
width
height
```

This is the same kind of object-region information used later in object detection systems such as YOLO.

---

## Color Detection

Color detection uses HSV color ranges:

```cpp
cv::cvtColor(image, hsv_image, cv::COLOR_BGR2HSV);

cv::inRange(
    hsv_image,
    lower_color,
    upper_color,
    mask
);
```

The mask shows:

```text
White = detected color
Black = not detected
```

This is useful for detecting colored objects, markers, blocks, balls, and robot targets.

---

## Results

Screenshots will be placed in the `results/` folder.

Planned results:

```text
results/
├── grayscale.png
├── blur.png
├── edge_detection.png
├── contours.png
├── contour_filtering.png
├── object_centers.png
├── bounding_boxes.png
├── color_detection.png
└── color_detection_contours.png
```

---

## Current Milestone

### Milestone 1 - Static Image Computer Vision Foundation

Completed:

```text
Static Image Processing
↓
Contour Detection
↓
Object Center Detection
↓
Bounding Boxes
↓
Color-Based Target Detection
```

---

## Next Milestone

### Milestone 2 - Real-Time Camera Vision

Next, this project will move from static images to live camera input:

```text
Static Image Processing
↓
Real-Time Camera Tracking
↓
Color Object Tracking
↓
Direction Decision
↓
Robot Vision Control
```

---

## Future Direction

After real-time camera vision, the next major milestone will be:

```text
YOLO Object Detection
↓
Real-Time AI Detection
↓
Object Coordinates
↓
Robot Arm Integration
↓
Physical AI
```
