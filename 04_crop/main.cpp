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

    std::cout << "Image width: " << image.cols << std::endl;
    std::cout << "Image height: " << image.rows << std::endl;

    // Crop Region (x, y, width, height)
    cv::Rect roi(1300, 200, 3800, 3000);

    // making sure ROI stays inside image boundary
    cv::Rect image_boundary(0, 0, image.cols, image.rows);

    roi = roi & image_boundary;

    // crop image
    cv::Mat cropped_image = image(roi);

    // create a copy preview on the crop
    cv::Mat crop_preview = image.clone();
    cv::rectangle(crop_preview, roi, cv::Scalar(0, 255, 0), 8);

    ImageIO::SaveImage(RESULT_DIR / "04_crop_preview.png", crop_preview);
    ImageIO::SaveImage(RESULT_DIR / "04_crop.png", cropped_image);

    cv::imshow("Orginal", image);
    cv::imshow("Cropped", cropped_image);
    cv::imshow("Original with crop Area", crop_preview);
    
    cv::waitKey(0);
    cv::destroyAllWindows();

    return 0;
}