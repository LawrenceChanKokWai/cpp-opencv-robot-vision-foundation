#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"

int main()
{
    // Read & Check
    cv::Mat image = cv::imread((IMAGE_DIR / "robot.jpg").string());
    if (image.empty())
    {
        std::cout << "Image not found" << std::endl;
        return -1;
    }

    // convert to BGR to HSV
    cv::Mat hsv_image;
    cv::cvtColor(image, hsv_image, cv::COLOR_BGR2HSV);

    // create Mask image
    cv::Mat mask;
    cv::Scalar lower_green(25, 20, 20);
    cv::Scalar upper_green(95, 255, 255);
    cv::inRange(hsv_image, lower_green, upper_green, mask);
    std::cout << "Detected pixels: " << cv::countNonZero(mask) << std::endl;

    // create Result Image
    cv::Mat result;
    cv::bitwise_and(image, image, result, mask);

    // Display
    cv::imshow("Original", image);
    cv::imshow("HSV", hsv_image);
    cv::imshow("Mask", mask);
    cv::imshow("Detected Green", result);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}