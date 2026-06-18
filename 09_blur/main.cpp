#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty()) { return -1; }

    cv::Mat gray_image;
    cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

    cv::Mat blurred_image;
    cv::GaussianBlur(gray_image, blurred_image, cv::Size(7, 7), 0);

    ImageIO::SaveImage(RESULT_DIR / "09_blur.png", blurred_image);

    cv::imshow("Original", image);
    cv::imshow("Grayscale", gray_image);
    cv::imshow("Blurred", blurred_image);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}