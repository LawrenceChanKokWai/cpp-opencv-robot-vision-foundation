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

    cv::Rect roi(100, 100, 300, 300);
    cv::Mat cropped_image = image(roi);

    cv::imshow("Orginal", image);
    cv::imshow("Cropped", cropped_image);
    
    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}