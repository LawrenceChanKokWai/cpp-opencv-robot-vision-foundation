
#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty()) { return -1; }

    cv::line(
        image,
        cv::Point(50, 50),
        cv::Point(300, 300),
        cv::Scalar(0, 0, 255),
        3
    );

    cv::rectangle(
        image,
        cv::Point(400, 100),
        cv::Point(700, 400),
        cv::Scalar(0, 255, 0),
        3
    );

    cv::circle(
        image,
        cv::Point(900, 300),
        100,
        cv::Scalar(0, 255, 0),
        3
    );

    cv::putText(
        image,
        "Robot",
        cv::Point(50, 500),
        cv::FONT_HERSHEY_SIMPLEX,
        2, 
        cv::Scalar(255, 255, 255),
        3
    );

    ImageIO::SaveImage(RESULT_DIR / "07_draw_shape.png", image);

    cv::imshow("Drawing", image);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}