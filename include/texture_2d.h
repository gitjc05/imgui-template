/**
 * @file texture_2d.h
 * @brief Minimal RAII wrapper for an OpenGL 2D texture.
 */

#pragma once

#include <cstddef>

#include <glad/glad.h>

/**
 * @brief Owns a GL_TEXTURE_2D object and uploads 8-bit pixel buffers.
 */
class Texture2D {
public:
    /**
     * @brief Creates the OpenGL texture object.
     */
    Texture2D();

    /**
     * @brief Deletes the OpenGL texture object.
     */
    ~Texture2D();

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;
    /**
     * @brief Transfers ownership of another texture handle.
     */
    Texture2D(Texture2D&& other) noexcept;

    /**
     * @brief Replaces this texture with another texture handle.
     */
    Texture2D& operator=(Texture2D&& other) noexcept;

    /**
     * @brief Uploads pixels, reallocating only when size or internal format changes.
     * @param width Texture width in pixels.
     * @param height Texture height in pixels.
     * @param pixelFormat External OpenGL pixel format.
     * @param pixels Pointer to the first pixel.
     * @param rowStrideBytes Source row stride in bytes; zero means tightly packed.
     */
    void upload(
        int width,
        int height,
        GLenum pixelFormat,
        const void* pixels,
        std::size_t rowStrideBytes = 0);

    /**
     * @brief Returns the OpenGL texture name.
     */
    [[nodiscard]] GLuint id() const noexcept { return id_; }

    /**
     * @brief Returns the last uploaded texture width.
     */
    [[nodiscard]] int width() const noexcept { return width_; }

    /**
     * @brief Returns the last uploaded texture height.
     */
    [[nodiscard]] int height() const noexcept { return height_; }

private:
    GLuint id_ = 0;
    int width_ = 0;
    int height_ = 0;
    GLint internalFormat_ = 0;
};
