/**
 * @file opencv_texture.h
 * @brief Adapter from 512x384 OpenCV mats to the primary OpenGL texture.
 */

#pragma once

class Texture2D;

namespace cv {
class Mat;
}

/**
 * @brief Uploads an 8-bit, 512x384 OpenCV image.
 * @param texture Destination OpenGL texture.
 * @param image Source mat; supports grayscale, BGR, and BGRA layouts.
 */
void uploadCvMat(Texture2D& texture, const cv::Mat& image);
