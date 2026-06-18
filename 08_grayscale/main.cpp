#include <iostream>
#include<opencv2/opencv.hpp>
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

    std::cout << "Original Channels: " << image.channels() << std::endl;
    std::cout << "Gray Image: " << gray_image.channels() << std::endl;

    cv::imshow("Orginal", image);
    cv::imshow("GrayScale", gray_image);

    cv::waitKey(0);
    cv::destroyAllWindows();
    
    return 0;
}