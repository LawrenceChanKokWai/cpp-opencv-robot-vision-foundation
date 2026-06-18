#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"

int main()
{
    // [Read]
    cv::Mat image = cv::imread((IMAGE_DIR / "robot.jpg").string());

    // Check
    if (image.empty())
    {
        std::cout << "Image Not Found" << std::endl;
        return -1;
    }
    
    // Resize
    cv::Mat resized_image;
    cv::resize(image, resized_image, cv::Size(640, 480));

    // Display Normal
    cv::imshow("Original Image", image);

    // Display Resize
    cv::imshow("Resized Image", resized_image);

    // WaitKey
    cv::waitKey(0);

    // close all window
    cv::destroyAllWindows();

    return 0;
}