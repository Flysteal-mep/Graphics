#pragma once

#include <glad/gl.h>

class RenderTexture
{
public:
    RenderTexture() = default;
    ~RenderTexture();

    // Delete the copy constructor
    RenderTexture(const RenderTexture&) = delete;
    // Delete the copy assignment operator (no more a = b)
    RenderTexture& operator=(const RenderTexture&) = delete;

    // Recreates the texture ONLY when when changes
    void Resize(int width, int height, GLuint imageUnit = 0);

    GLuint Get() const;
    int GetWidth() const;
    int GetHeight() const;

private:
    void Destroy();

    GLuint m_texture = 0;
    int m_width = 0;
    int m_height = 0;
};
