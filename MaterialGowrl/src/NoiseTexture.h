#pragma once
#include <glad/glad.h>
#include <vector>
#include <functional>

class NoiseTexture {
public:
    NoiseTexture(int width, int height) : m_width(width), m_height(height) {
        m_pixels.resize(width * height);

        glGenTextures(1, &m_id);
        glBindTexture(GL_TEXTURE_2D, m_id);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0,
            GL_RED, GL_FLOAT, nullptr);
    }

    ~NoiseTexture() { glDeleteTextures(1, &m_id); }

    // Call this whenever noise parameters change
    void update(std::function<float(float, float)> noiseFn) {
        for (int y = 0; y < m_height; y++) {
            for (int x = 0; x < m_width; x++) {
                m_pixels[y * m_width + x] = noiseFn(
                    (float)x / m_width,
                    (float)y / m_height
                );
            }
        }
        glBindTexture(GL_TEXTURE_2D, m_id);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_width, m_height,
            GL_RED, GL_FLOAT, m_pixels.data());
    }

    GLuint id()     const { return m_id; }
    int    width()  const { return m_width; }
    int    height() const { return m_height; }

private:
    GLuint m_id;
    int m_width, m_height;
    std::vector<float> m_pixels;
};