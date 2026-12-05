#include "RenderTexture.hpp"
#include <stdexcept>

RenderTexture::~RenderTexture()
{
    Destroy();
}

void RenderTexture::Resize(int width, int height, GLuint imageUnit)
{
    if (width <= 0 || height <= 0)
    {
        throw std::runtime_error("- RenderTexture: size must be greater than zero");
    }

    if (m_texture && width == m_width && height == m_height)
    {
        return;
    }

    Destroy();

    m_width = width;
    m_height = height;

    glGenTextures(1, &m_texture);
    if (!m_texture)
    {
        throw std::runtime_error("- RenderTexture: failed to create texture");
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_texture);

    // OpemGL uses S and T insted of U V or X Y (for 3D is R)
    // https://learnopengl.com/Getting-started/Textures
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // https://learnopengl.com/Guest-Articles/2022/Compute-Shaders/Introduction
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA32F,
        m_width,
        m_height,
        0,
        GL_RGBA,
        GL_FLOAT,
        nullptr
    );

    // glGenerateMipmap(GL_TEXTURE_2D);
    glBindImageTexture(imageUnit, m_texture, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RGBA32F);
}

GLuint RenderTexture::Get() const
{
    return m_texture;
}

int RenderTexture::GetWidth() const
{
    return m_width;
}

int RenderTexture::GetHeight() const
{
    return m_height;
}


// private


void RenderTexture::Destroy()
{
    if (m_texture)
    {
        glDeleteTextures(1, &m_texture);
        m_texture = 0;
    }

    m_width = 0;
    m_height = 0;
}
