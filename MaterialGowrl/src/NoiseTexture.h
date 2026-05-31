#pragma once
#include <glad/glad.h>
#include <functional>
#include <vector>

class NoiseTexture {
public:
    NoiseTexture(int width, int height) : m_width(width), m_height(height) {
        allocate();
    }

    ~NoiseTexture() { glDeleteTextures(1, &m_id); }

    void update(std::function<float(float, float)> noiseFn) {
        for (int y = 0; y < m_height; y++) {
            for (int x = 0; x < m_width; x++) {
                m_pixels[y * m_width + x] = noiseFn(
                    static_cast<float>(x) / m_width,
                    static_cast<float>(y) / m_height
                );
            }
        }
        glBindTexture(GL_TEXTURE_2D, m_id);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_width, m_height,
            GL_RED, GL_FLOAT, m_pixels.data());
    }

    void resize(int width, int height) {
        if (width == m_width && height == m_height) return;
        m_width = width;
        m_height = height;
        glDeleteTextures(1, &m_id);
        allocate();
    }

    GLuint id()     const { return m_id; }
    int    width()  const { return m_width; }
    int    height() const { return m_height; }

private:
    void allocate() {
        m_pixels.resize(m_width * m_height);

        glGenTextures(1, &m_id);
        glBindTexture(GL_TEXTURE_2D, m_id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_G, GL_RED);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_B, GL_RED);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, m_width, m_height, 0,
            GL_RED, GL_FLOAT, nullptr);
    }

    GLuint m_id;
    int m_width, m_height;
    std::vector<float> m_pixels;
};