#ifndef IMAGE_IO_H
#define IMAGE_IO_H

#include <filesystem>
#include <opencv2/opencv.hpp>

namespace ImageIO
{
    cv::Mat ReadImage(const std::filesystem::path &image_path);
    bool SaveImage(const std::filesystem::path &output_path, const cv::Mat &image);
}

# endif