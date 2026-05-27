#pragma once
#include <glad/glad.h>
#include <string>
#include <iostream>

class QuadRenderer {
public:
    QuadRenderer() {
        // Full screen quad
        float verts[] = {
            // pos (xy)   uv
            -1.0f, -1.0f, 0.0f, 0.0f,
             1.0f, -1.0f, 1.0f, 0.0f,
             1.0f,  1.0f, 1.0f, 1.0f,
            -1.0f,  1.0f, 0.0f, 1.0f
        };
        unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
        glGenBuffers(1, &m_ebo);

        glBindVertexArray(m_vao);

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        // position attribute
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        // uv attribute
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);

        buildShader("0.0");
    }

    ~QuadRenderer() {
        glDeleteVertexArrays(1, &m_vao);
        glDeleteBuffers(1, &m_vbo);
        glDeleteBuffers(1, &m_ebo);
        if (m_shader) glDeleteProgram(m_shader);
    }


    bool buildShader(const std::string& mainBody,
        const std::string& functions = "") {
        const std::string vertSrc = R"glsl(
	        #version 330 core
	        layout(location = 0) in vec2 aPos;
	        layout(location = 1) in vec2 aUV;
	        out vec2 uv;
	        void main() {
	            uv = aUV;
	            gl_Position = vec4(aPos, 0.0, 1.0);
	        }
	    )glsl";

        // Assemble the fragment shader from the node graph output
        std::string fragSrc =
            "#version 330 core\n"
            "in vec2 uv;\n"
            "out vec4 fragColor;\n"
            + functions +
            "\nvoid main() {\n"
            + mainBody +
            "}\n";


        GLuint newShader = compile(vertSrc, fragSrc);
        if (!newShader) return false; // keep old shader on compile error

        if (m_shader) glDeleteProgram(m_shader);
        m_shader = newShader;
        m_lastError = "";
        return true;
    }

    void render() {
        if (!m_shader) return;
        glUseProgram(m_shader);
        glBindVertexArray(m_vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    void setTime(float t) {
        if (!m_shader) return;
        glUseProgram(m_shader);
        GLint loc = glGetUniformLocation(m_shader, "u_time");
        if (loc != -1) glUniform1f(loc, t);
    }

    bool hasTimeUniform() const {
        if (!m_shader) return false;
        return glGetUniformLocation(m_shader, "u_time") != -1;
    }

    // Returns the last compile error if any
    const std::string& lastError() const { return m_lastError; }
    bool hasError()                const { return !m_lastError.empty(); }

private:
    GLuint compile(const std::string& vertSrc, const std::string& fragSrc) {
        auto compileStage = [&](GLenum type, const std::string& src) -> GLuint {
            GLuint id = glCreateShader(type);
            const char* c = src.c_str();
            glShaderSource(id, 1, &c, nullptr);
            glCompileShader(id);

            GLint ok;
            glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
            if (!ok) {
                char log[1024];
                glGetShaderInfoLog(id, sizeof(log), nullptr, log);
                m_lastError = log;
                glDeleteShader(id);
                return 0;
            }
            return id;
            };

        GLuint vert = compileStage(GL_VERTEX_SHADER, vertSrc);
        GLuint frag = compileStage(GL_FRAGMENT_SHADER, fragSrc);
        if (!vert || !frag) {
            if (vert) glDeleteShader(vert);
            if (frag) glDeleteShader(frag);
            return 0;
        }

        GLuint prog = glCreateProgram();
        glAttachShader(prog, vert);
        glAttachShader(prog, frag);
        glLinkProgram(prog);
        glDeleteShader(vert);
        glDeleteShader(frag);

        GLint ok;
        glGetProgramiv(prog, GL_LINK_STATUS, &ok);
        if (!ok) {
            char log[1024];
            glGetProgramInfoLog(prog, sizeof(log), nullptr, log);
            m_lastError = log;
            glDeleteProgram(prog);
            return 0;
        }
        return prog;
    }

    GLuint      m_vao = 0;
    GLuint      m_vbo = 0;
    GLuint      m_ebo = 0;
    GLuint      m_shader = 0;
    std::string m_lastError;
};