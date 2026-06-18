
#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

using namespace std;

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty())
    {
        return -1;
    }

    cv::Mat horizontal_flip;
    cv::flip(image, horizontal_flip, 1);

    cv::Mat vertical_flip;
    cv::flip(image, vertical_flip, 0);

    cv::Mat both_flip;
    cv::flip(image, both_flip, -1);

    ImageIO::SaveImage(RESULT_DIR / "05_horizontal_flip.png", horizontal_flip);
    ImageIO::SaveImage(RESULT_DIR / "05_vertical_flip.png", vertical_flip);
    ImageIO::SaveImage(RESULT_DIR / "05_both_flip.png", both_flip);

    cv::imshow("Orginal", image);
    cv::imshow("Horizontal Flip", horizontal_flip);
    cv::imshow("Vertical Flip", vertical_flip);
    cv::imshow("Both Flip", both_flip);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}