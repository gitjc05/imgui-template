#pragma once

class Texture2D;

namespace cv {
class Mat;
}

// Uploads an 8-bit, 512x384 OpenCV image. Supports grayscale, BGR, and BGRA mats.
void uploadCvMat(Texture2D& texture, const cv::Mat& image);
