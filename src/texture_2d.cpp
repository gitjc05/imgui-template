/**
 * @file texture_2d.cpp
 * @brief OpenGL texture allocation and upload implementation.
 */

#include "texture_2d.h"

#include <stdexcept>
#include <utility>

namespace {
/**
 * @brief Maps external pixel formats to sized internal texture formats.
 */
GLint internalFormatFor(GLenum pixelFormat) {
    switch (pixelFormat) {
    case GL_RED:
        return GL_R8;
    case GL_RGB:
    case GL_BGR:
        return GL_RGB8;
    case GL_RGBA:
    case GL_BGRA:
        return GL_RGBA8;
    default:
        throw std::invalid_argument("Unsupported texture pixel format");
    }
}

/**
 * @brief Returns the 8-bit channel count for a supported external format.
 */
GLint channelCountFor(GLenum pixelFormat) {
    switch (pixelFormat) {
    case GL_RED:
        return 1;
    case GL_RGB:
    case GL_BGR:
        return 3;
    case GL_RGBA:
    case GL_BGRA:
        return 4;
    default:
        throw std::invalid_argument("Unsupported texture pixel format");
    }
}
} // namespace

Texture2D::Texture2D() {
    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

Texture2D::~Texture2D() {
    if (id_ != 0) {
        glDeleteTextures(1, &id_);
    }
}

Texture2D::Texture2D(Texture2D&& other) noexcept
    : id_(std::exchange(other.id_, 0)),
      width_(std::exchange(other.width_, 0)),
      height_(std::exchange(other.height_, 0)),
      internalFormat_(std::exchange(other.internalFormat_, 0)) {}

Texture2D& Texture2D::operator=(Texture2D&& other) noexcept {
    if (this != &other) {
        if (id_ != 0) {
            glDeleteTextures(1, &id_);
        }
        id_ = std::exchange(other.id_, 0);
        width_ = std::exchange(other.width_, 0);
        height_ = std::exchange(other.height_, 0);
        internalFormat_ = std::exchange(other.internalFormat_, 0);
    }
    return *this;
}

void Texture2D::upload(
    int width,
    int height,
    GLenum pixelFormat,
    const void* pixels,
    std::size_t rowStrideBytes) {
    if (width <= 0 || height <= 0 || pixels == nullptr) {
        throw std::invalid_argument("Texture upload requires non-empty pixel data");
    }

    const GLint internalFormat = internalFormatFor(pixelFormat);
    const GLint channelCount = channelCountFor(pixelFormat);
    const std::size_t packedRowBytes = static_cast<std::size_t>(width) * channelCount;
    if (rowStrideBytes != 0 &&
        (rowStrideBytes < packedRowBytes || rowStrideBytes % channelCount != 0)) {
        throw std::invalid_argument("Texture row stride must contain whole pixels");
    }

    const GLint rgbaSwizzle[] = {GL_RED, GL_GREEN, GL_BLUE, GL_ALPHA};
    const GLint grayscaleSwizzle[] = {GL_RED, GL_RED, GL_RED, GL_ONE};

    glBindTexture(GL_TEXTURE_2D, id_);
    glTexParameteriv(
        GL_TEXTURE_2D,
        GL_TEXTURE_SWIZZLE_RGBA,
        pixelFormat == GL_RED ? grayscaleSwizzle : rgbaSwizzle);

    GLint unpackAlignment = 0;
    GLint unpackRowLength = 0;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &unpackAlignment);
    glGetIntegerv(GL_UNPACK_ROW_LENGTH, &unpackRowLength);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(
        GL_UNPACK_ROW_LENGTH,
        rowStrideBytes == 0 ? 0 : static_cast<GLint>(rowStrideBytes / channelCount));

    if (width == width_ && height == height_ && internalFormat == internalFormat_) {
        glTexSubImage2D(
            GL_TEXTURE_2D,
            0,
            0,
            0,
            width,
            height,
            pixelFormat,
            GL_UNSIGNED_BYTE,
            pixels);
    } else {
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            internalFormat,
            width,
            height,
            0,
            pixelFormat,
            GL_UNSIGNED_BYTE,
            pixels);
    }

    glPixelStorei(GL_UNPACK_ALIGNMENT, unpackAlignment);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, unpackRowLength);

    width_ = width;
    height_ = height;
    internalFormat_ = internalFormat;
}
