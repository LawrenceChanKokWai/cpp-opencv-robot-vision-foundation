
#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"

using namespace std;

int main()
{
    cv::Mat image = cv::imread((IMAGE_DIR / "robot.jpg").string());

    if (image.empty())
    {
        cout << "Image not Found" << endl;
        return -1;
    }

    cv::Mat horizontal_flip;
    cv::flip(image, horizontal_flip, 1);

    cv::Mat vertical_flip;
    cv::flip(image, vertical_flip, 0);

    cv::Mat both_flip;
    cv::flip(image, both_flip, -1);

    cv::imshow("Orginal", image);
    cv::imshow("Horizontal Flip", horizontal_flip);
    cv::imshow("Vertical Flip", vertical_flip);
    cv::imshow("Both Flip", both_flip);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}