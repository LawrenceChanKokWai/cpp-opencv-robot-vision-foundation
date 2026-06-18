#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>
#include "Path.h"

int main()
{
    // 1. Read image & Check image
    cv::Mat image = cv::imread((IMAGE_DIR / "robot.jpg").string());
    if (image.empty())
    {
        std::cout << "Image Not Found" << std::endl;
        return -1;
    }

    // 2. Convert image to gray
    cv::Mat gray_image;
    cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

    // 3. Convert gray to blurred
    cv::Mat blurred_image;
    cv::GaussianBlur(gray_image, blurred_image, cv::Size(7, 7), 0);

    // 4. Convert blur to edge
    cv::Mat edge_image;
    cv::Canny(blurred_image, edge_image, 100, 200);

    // 5. All detected vector contours
    std::vector<std::vector<cv::Point>> contours;

    // 6. Hierarchy contour information
    std::vector<cv::Vec4i> hierarchy;

    // 7. Find contours from the edge image
    cv::findContours(edge_image, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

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