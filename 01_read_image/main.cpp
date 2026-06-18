#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"

int main()
{
    // Read image 
    cv::Mat image = cv::imread((IMAGE_DIR / "robot.jpg").string());

    // Check for image
    if (image.empty())
    {
        std::cout << "Image not found." << std::endl;
        return -1;
    }

    // Display image
    cv::imshow("Robot Image", image);

    // wait for a keypress
    cv::waitKey(0);

    // close all windows
    cv::destroyAllWindows();
    
    return 0;
}