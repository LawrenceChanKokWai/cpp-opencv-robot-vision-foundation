#include <iostream>
#include <opencv2/opencv.hpp>

int main()
{
    cv::Mat image = cv::imread("../images/robot.jpg");

    if (image.empty())
    {
        std::cout << "Image Not Found" << std::endl;
        return -1;
    }

    cv::Mat resize_640_480;
    cv::resize(image, resize_640_480, cv::Size(640, 480));

    cv::Mat resize_300_300;
    cv::resize(image, resize_300_300, cv::Size(300, 300));

    cv::imshow("Original", image);
    cv::imshow("640_480", resize_640_480);
    cv::imshow("300_300", resize_300_300);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}