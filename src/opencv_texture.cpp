/**
 * @file opencv_texture.cpp
 * @brief OpenCV mat validation and texture upload dispatch.
 */

#include "opencv_texture.h"

#include <stdexcept>

#include <glad/glad.h>
#include <opencv2/core/mat.hpp>

#include "texture_2d.h"

void uploadCvMat(Texture2D& texture, const cv::Mat& image) {
    if (image.empty()) {
        throw std::invalid_argument("Cannot upload an empty cv::Mat");
    }
    if (image.cols != 512 || image.rows != 384) {
        throw std::invalid_argument("Primary image cv::Mat must be 512x384");
    }
    if (image.depth() != CV_8U) {
        throw std::invalid_argument("Primary image cv::Mat must use 8-bit channels");
    }

    GLenum pixelFormat = 0;
    switch (image.channels()) {
    case 1:
        pixelFormat = GL_RED;
        break;
    case 3:
        pixelFormat = GL_BGR;
        break;
    case 4:
        pixelFormat = GL_BGRA;
        break;
    default:
        throw std::invalid_argument("Primary image cv::Mat must have 1, 3, or 4 channels");
    }

    texture.upload(image.cols, image.rows, pixelFormat, image.data, image.step[0]);
}
