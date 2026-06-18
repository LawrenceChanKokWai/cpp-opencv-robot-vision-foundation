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

    std::filesystem::create_directories(RESULT_DIR);
    std::filesystem::path output_path = RESULT_DIR / "01_original_image.png";

    bool saved = cv::imwrite(output_path.string(), image);
    if (saved)
    {
        std::cout << "Image saved to: " << output_path << std::endl;
    }
    else 
    {
        std::cout << "Failed to save image" << std::endl;
    }

    // Display image
    cv::imshow("Robot Image", image);

    // wait for a keypress
    cv::waitKey(0);

    // close all windows
    cv::destroyAllWindows();
    
    return 0;
}