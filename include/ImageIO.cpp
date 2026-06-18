#include <iostream>
#include "ImageIO.h"

namespace ImageIO
{
    cv::Mat ReadImage(const std::filesystem::path &image_path)
    {
        cv::Mat image = cv::imread(image_path.string());
        if (image.empty())
        {
            std::cout << "Image not found" << std::endl;
        }
        return image;
    }

    bool SaveImage(const std::filesystem::path &output_path, const cv::Mat &image)
    {
        if (image.empty())
        {
            std::cout << "Unable to save image" << std::endl;
            return false;
        }

        std::filesystem::create_directories(output_path.parent_path());
        
        bool isSaved = cv::imwrite(output_path.string(), image);
        if (isSaved)
        {
            std::cout << "Saved image to: " << output_path << std::endl;
        }
        else 
        {
            std::cout << "Unable to save image: " << output_path << std::endl;
        }
        return isSaved;
    }
}