#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>
#include "Path.h"
#include "ImageIO.h"

int main() 
{
    cv::Mat image = ImageIO::ReadImage(IMAGE_DIR / "robot.jpg");
    if (image.empty()) { return -1; }

    //Convertion Pipeline
    cv::Mat gray_image;
    cv::cvtColor(image, gray_image, cv::COLOR_BGR2GRAY);

    cv::Mat blurred_image;
    cv::GaussianBlur(gray_image, blurred_image, cv::Size(7, 7), 0);

    cv::Mat edge_image;
    cv::Canny(blurred_image, edge_image, 100, 200);

    //Contours
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;

    cv::findContours(
        edge_image,
        contours,
        hierarchy,
        cv::RETR_EXTERNAL,
        cv::CHAIN_APPROX_SIMPLE
    );

    cv::Mat center_image = image.clone();

    // Loop through the contours
    for (int i=0; i<contours.size(); i++)
    {
        // calculate the area of current contour
        double area = cv::contourArea(contours[i]);

        // ignore small noisy contours
        if (area > 5000)
        {
            // calculate moments of current contour
            cv::Moments moment = cv::moments(contours[i]);

            // prepare division by zero
            if (moment.m00 != 0)
            {
                // calculate center x-coordinate
                int center_x = moment.m10 / moment.m00;

                // calculate center y-coordinate
                int center_y = moment.m01 / moment.m00;

                // draw the contour in green
                cv::drawContours(center_image, contours, i, cv::Scalar(0, 255, 0), 2);

                // draw center point in red
                cv::circle(center_image, cv::Point(center_x, center_y), 10, cv::Scalar(0, 0, 255), -1);

                // print center coordinate
                std::cout << "Contour " << i << " center: (" << center_x << ", " << center_y << ")" << std::endl;
            }
        }
    }

    ImageIO::SaveImage(RESULT_DIR / "12_object_center.png", center_image);

    // Display Images
    cv::imshow("Original", image);
    cv::imshow("Edges", edge_image);
    cv::imshow("Object Center", center_image);

    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}