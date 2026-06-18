#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"

int main()
{
    cv::Mat image = cv::imread((IMAGE_DIR / "robot.jpg").string());

    if (image.empty())
    {
        std::cout << "Image Not Found" << std::endl;
        return -1;
    }

    cv::Mat gray_image;
    cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

    cv::Mat blurred_image;
    cv::GaussianBlur(gray_image, blurred_image, cv::Size(7, 7), 0);

    cv::imshow("Original", image);
    cv::imshow("Grayscale", gray_image);
    cv::imshow("Blurred", blurred_image);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}