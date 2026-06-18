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

    cv::Mat edge_image;
    cv::Canny(blurred_image, edge_image, 50, 150);
    cv::dilate(edge_image, edge_image, cv::Mat(), cv::Point(-1, -1), 1);

    ImageIO::SaveImage(RESULT_DIR / "10_edge.png", edge_image);

    cv::imshow("Orginal", image);
    cv::imshow("Gray", gray_image);
    cv::imshow("Blurred", blurred_image);
    cv::imshow("Edges", edge_image);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}