#include <iostream>
#include<opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty()) { return -1; }

    cv::Mat gray_image;
    cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

    std::cout << "Original Channels: " << image.channels() << std::endl;
    std::cout << "Gray Image: " << gray_image.channels() << std::endl;

    ImageIO::SaveImage(RESULT_DIR / "08_grayscale.png", gray_image);

    cv::imshow("Orginal", image);
    cv::imshow("GrayScale", gray_image);

    cv::waitKey(0);
    cv::destroyAllWindows();
    
    return 0;
}