#pragma once

#include <cstddef>

#include <glad/glad.h>

class Texture2D {
public:
    Texture2D();
    ~Texture2D();

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;
    Texture2D(Texture2D&& other) noexcept;
    Texture2D& operator=(Texture2D&& other) noexcept;

    void upload(
        int width,
        int height,
        GLenum pixelFormat,
        const void* pixels,
        std::size_t rowStrideBytes = 0);

    [[nodiscard]] GLuint id() const noexcept { return id_; }
    [[nodiscard]] int width() const noexcept { return width_; }
    [[nodiscard]] int height() const noexcept { return height_; }

private:
    GLuint id_ = 0;
    int width_ = 0;
    int height_ = 0;
    GLint internalFormat_ = 0;
};
