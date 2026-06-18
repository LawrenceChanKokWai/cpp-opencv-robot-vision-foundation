
#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty()) { return -1; }

    cv::Mat clockwise_90;
    cv::rotate(image, clockwise_90, cv::ROTATE_90_CLOCKWISE);

    cv::Mat rotate_180;
    cv::rotate(image, rotate_180, cv::ROTATE_180);

    cv::Mat counterclockwise_90;
    cv::rotate(image, counterclockwise_90, cv::ROTATE_90_COUNTERCLOCKWISE);

    ImageIO::SaveImage(RESULT_DIR / "06_clockwise_90.png", clockwise_90);
    ImageIO::SaveImage(RESULT_DIR / "06_rotate_180.png", rotate_180);
    ImageIO::SaveImage(RESULT_DIR / "06_counterclockwise_90.png", counterclockwise_90);

    cv::imshow("Original", image);
    cv::imshow("Clockwise 90", clockwise_90);
    cv::imshow("Rotate 180", rotate_180);
    cv::imshow("Counter Clockwise 90", counterclockwise_90);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}