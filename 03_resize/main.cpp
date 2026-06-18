#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    // [Read and Check]
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty())
    {
        return -1;
    }
    
    // Resize
    cv::Mat resized_image;
    cv::resize(image, resized_image, cv::Size(640, 480));

    // save image
    ImageIO::SaveImage(RESULT_DIR / "03_resized_image.png", resized_image);

    // Display Normal
    cv::imshow("Original Image", image);

    // Display Resize
    cv::imshow("Resized Image", resized_image);

    // WaitKey
    cv::waitKey(0);

    // close all window
    cv::destroyAllWindows();

    return 0;
}