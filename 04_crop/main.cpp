#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty())
    {
        return -1;
    }

    cv::Rect roi(100, 100, 300, 300);
    cv::Mat cropped_image = image(roi);

    ImageIO::SaveImage(RESULT_DIR / "04_crop.png", cropped_image);

    cv::imshow("Orginal", image);
    cv::imshow("Cropped", cropped_image);
    
    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}