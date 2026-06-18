#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    // Read image & Check
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty())
    {
        return -1;
    }

    // Get image properties
    int height = image.rows;
    int width = image.cols;
    int channels = image.channels();
    int type = image.type();

    // Print image properties
    std::cout << "Image Properties" << std::endl;
    std::cout << "Width: " << width << std::endl;
    std::cout << "Height: " << height << std::endl;
    std::cout << "Channels: " << channels << std::endl;
    std::cout << "Size: " << image.size() << std::endl;
    std::cout << "Type: " << type << std::endl;

    // Create a copy of the image for annotation
    cv::Mat result_image = image.clone();

    // Write image information on the image
    cv::putText(result_image, "Image Properties",
        cv::Point(30, 50),
        cv::FONT_HERSHEY_SIMPLEX,
        1.0,
        cv::Scalar(0, 255, 0),
        2
    );

    cv::putText(
        result_image,
        "Width: " + std::to_string(width),
        cv::Point(30, 100),
        cv::FONT_HERSHEY_SIMPLEX,
        0.8,
        cv::Scalar(0, 255, 0),
        2
    );

    cv::putText(
        result_image,
        "Height: " + std::to_string(height),
        cv::Point(30, 140),
        cv::FONT_HERSHEY_SIMPLEX,
        0.8,
        cv::Scalar(0, 255, 0),
        2
    );

    cv::putText(
        result_image,
        "Channels: " + std::to_string(channels),
        cv::Point(30, 180),
        cv::FONT_HERSHEY_SIMPLEX,
        0.8,
        cv::Scalar(0, 255, 0),
        2
    );

    cv::putText(
        result_image,
        "Type: " + std::to_string(type),
        cv::Point(30, 220),
        cv::FONT_HERSHEY_SIMPLEX,
        0.8,
        cv::Scalar(0, 255, 0),
        2
    );

    // Save result image
    ImageIO::SaveImage(RESULT_DIR / "02_image_properties.png", result_image);


    // Display original image
    cv::imshow(
        "Original Image",
        image
    );

    // Display annotated image
    cv::imshow(
        "Image Properties",
        result_image
    );

    // Wait for keypress
    cv::waitKey(0);

    // Close all windows
    cv::destroyAllWindows();

    return 0;
}