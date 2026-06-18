
#include<iostream>
#include <opencv2/opencv.hpp>
#include <vector>
#include "Path.h"
#include "ImageIO.h"

const static int testAreaOne = 500;
const static int testAreaTwo = 1000;
const static int testAreaThree = 2000;
const static int testAreaFour = 3000;

int main()
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty()) { return -1; }

    // 1. Covert grayscale
    cv::Mat gray_image;
    cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

    // 2. Convert blur
    cv::Mat blurred_image;
    cv::GaussianBlur(gray_image, blurred_image, cv::Size(7, 7), 0);

    // 3. Detect edge
    cv::Mat edge_image;
    cv::Canny(blurred_image, edge_image, 100, 200);

    // 4. Contour vector
    std::vector<std::vector<cv::Point>> contours;

    // 5. Hierarchy vector
    std::vector<cv::Vec4i> hierarchy;

    // 6. Find Contour
    cv::findContours(edge_image, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 7. Create Copy from original image
    cv::Mat contour_image = image.clone();

    // 8. Loop through all contours
    int meaningful_contours = 0;
    for (int i=0; i<contours.size(); i++)
    {
        double area = cv::contourArea(contours[i]); //Calculate contour area
        std::cout << "Contour " << i << " Area: " << area << std::endl; // Print contour area
        
        // Filter small contours
        if (area > testAreaOne)
        {
            meaningful_contours ++;

            // Draw only large contours
            cv::drawContours(contour_image, contours, i, cv::Scalar(0, 255, 0), 2);
        }
    } 

    // 9. Displays contours
    std::cout << "Total Contours: " << contours.size() << std::endl;
    std::cout << "Meaningful Contours: " << meaningful_contours << std::endl;

    // 10. Display images
    cv::imshow("Original", image);
    cv::imshow("Edges", edge_image);
    cv::imshow("Filtered Contours", contour_image);

    ImageIO::SaveImage(RESULT_DIR / "11B_contour_area.png", contour_image);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}