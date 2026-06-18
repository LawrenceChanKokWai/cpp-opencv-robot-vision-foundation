#include <iostream>
#include <opencv2/opencv.hpp>
#include "Path.h"
#include "ImageIO.h"

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty()) { return -1; }

    cv::Mat gray_image;
    cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

    cv::Mat blurred_image;
    cv::GaussianBlur(gray_image, blurred_image, cv::Size(7, 7), 0);

    cv::Mat edge_image;
    cv::Canny(blurred_image, edge_image, 100, 200);

    std::vector<std::vector<cv::Point>> contours;   // vector of vectors storing detected contours
    std::vector<cv::Vec4i> hierarchy; // vector to store hierarcy contours

    // Find contours
    cv::findContours(
        edge_image,
        contours,
        hierarchy,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );
    std::cout << "Number Of Contours: " << contours.size() << std:: endl; // Check on number of contour

    cv::Mat contour_image = image.clone();  // Create copy from original image
    cv::drawContours(contour_image, contours, -1, cv::Scalar(0, 255, 0), 2);    // Draw all contours

    ImageIO::SaveImage(RESULT_DIR / "11_contours.png", contour_image);

    // Display images
    cv::imshow("Orginal", image);
    cv::imshow("Edges", edge_image);
    cv::imshow("Contours", contour_image);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}