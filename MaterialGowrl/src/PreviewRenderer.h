#pragma once
#include <glad/glad.h>
#include <algorithm>
#include <string>
#include <vector>
#include <cmath>
#include <iostream>

// Simple vec3 for geometry generation
struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };

struct Vertex {
    Vec3 position;
    Vec3 normal;
    Vec2 uv;
};

enum class PreviewShape {
    Quad = 0,
    Plane = 1,
    Sphere = 2,
    Cube = 3
};

class PreviewRenderer {
public:
    PreviewRenderer() {
        buildShader("    fragColor = vec4(0.1, 0.1, 0.1, 1.0);\n", "");
        buildMesh(PreviewShape::Quad);
    }

    ~PreviewRenderer() {
        deleteMesh();
        if (m_shader) glDeleteProgram(m_shader);
    }

    PreviewShape getShape() const { return m_shape; }

    // Called by OutputNode whenever the graph changes
    bool buildShader(const std::string& mainBody,
        const std::string& functions = "")
    {
        const std::string vertSrc = R"glsl(
            #version 330 core
            layout(location = 0) in vec3 aPos;
            layout(location = 1) in vec3 aNormal;
            layout(location = 2) in vec2 aUV;

            uniform mat4 u_model;
            uniform mat4 u_view;
            uniform mat4 u_proj;

            out vec2 uv;
            out vec3 normal;
            out vec3 fragPos;

            void main() {
                uv      = aUV;
                normal  = mat3(transpose(inverse(u_model))) * aNormal;
                fragPos = vec3(u_model * vec4(aPos, 1.0));
                gl_Position = u_proj * u_view * u_model * vec4(aPos, 1.0);
            }
        )glsl";

        std::string fragSrc =
            "#version 330 core\n"
            "in vec2 uv;\n"
            "in vec3 normal;\n"
            "in vec3 fragPos;\n"
            "uniform vec3 u_camPos;\n"
            "out vec4 fragColor;\n"
            + functions +
            "\nvoid main() {\n"
            + mainBody +
            "}\n";

        GLuint newShader = compile(vertSrc, fragSrc);
        if (!newShader) return false;

        if (m_shader) glDeleteProgram(m_shader);
        m_shader = newShader;
        m_lastError = "";
        updateMatrices();
        return true;
    }

    void setShape(PreviewShape shape) {
        if (m_shape == shape) return;
        m_shape = shape;
        buildMesh(shape);
        updateMatrices();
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

    void render() {
        if (!m_shader || !m_vao) return;
        glUseProgram(m_shader);
        updateMatrices();
        glBindVertexArray(m_vao);
        glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    void handleInput() {
        if (m_shape == PreviewShape::Quad) return;

        // Only orbit when right mouse is held AND the preview panel is hovered
        if (ImGui::IsWindowHovered() &&
            ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {

            ImVec2 delta = ImGui::GetIO().MouseDelta;
            const float sensitivity = 0.005f;

            m_yaw += delta.x * sensitivity;
            m_pitch -= delta.y * sensitivity;

            // Clamp pitch to avoid flipping past poles
            const float pitchLimit = 1.5f; // ~85 degrees
            m_pitch = std::min(m_pitch, pitchLimit);
            m_pitch = std::max(m_pitch, -pitchLimit);
        }

        // Scroll to zoom
        if (ImGui::IsWindowHovered()) {
            float scroll = ImGui::GetIO().MouseWheel;
            if (scroll != 0.0f) {
                m_distance -= scroll * 0.2f;
                m_distance = std::max(m_distance, 0.5f);
                m_distance = std::min(m_distance, 10.0f);
            }
        }
    }

    const std::string& lastError() const { return m_lastError; }
    bool               hasError()  const { return !m_lastError.empty(); }

private:

    // -------------------------------------------------------------------
    // Matrix math column major, right handed

    struct Mat4 { float m[16] = {}; };

    static Mat4 identity() {
        Mat4 r;
        r.m[0] = 1; r.m[5] = 1; r.m[10] = 1; r.m[15] = 1;
        return r;
    }

    static Mat4 perspective(float fovY, float aspect, float near, float far) {
        Mat4 r;
        float f = 1.0f / tanf(fovY * 0.5f);
        r.m[0] = f / aspect;
        r.m[5] = f;
        r.m[10] = (far + near) / (near - far);
        r.m[11] = -1.0f;
        r.m[14] = (2.0f * far * near) / (near - far);
        return r;
    }

    static Mat4 lookAt(Vec3 eye, Vec3 center, Vec3 up) {
        Vec3 f = normalize({ center.x - eye.x,center.y - eye.y,center.z - eye.z });
        Vec3 s = normalize(cross(f, up));
        Vec3 u = cross(s, f);

        Mat4 r;
        r.m[0] = s.x;  r.m[4] = s.y;  r.m[8] = s.z;
        r.m[1] = u.x;  r.m[5] = u.y;  r.m[9] = u.z;
        r.m[2] = -f.x; r.m[6] = -f.y; r.m[10] = -f.z;
        r.m[12] = -(s.x * eye.x + s.y * eye.y + s.z * eye.z);
        r.m[13] = -(u.x * eye.x + u.y * eye.y + u.z * eye.z);
        r.m[14] = (f.x * eye.x + f.y * eye.y + f.z * eye.z);
        r.m[15] = 1;
        return r;
    }

    static Mat4 rotateY(float angle) {
        Mat4 r = identity();
        r.m[0] = cosf(angle);
        r.m[2] = sinf(angle);
        r.m[8] = -sinf(angle);
        r.m[10] = cosf(angle);
        return r;
    }

    static Mat4 rotateX(float angle) {
        Mat4 r = identity();
        r.m[5] = cosf(angle);
        r.m[6] = -sinf(angle);
        r.m[9] = sinf(angle);
        r.m[10] = cosf(angle);
        return r;
    }

    static Mat4 mul(const Mat4& a, const Mat4& b) {
        Mat4 r;
        for (int row = 0; row < 4; row++)
            for (int col = 0; col < 4; col++)
                for (int k = 0; k < 4; k++)
                    r.m[col * 4 + row] += a.m[k * 4 + row] * b.m[col * 4 + k];
        return r;
    }

    static Vec3 normalize(Vec3 v) {
        float l = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
        if (l < 0.0001f) return { 0,0,0 };
        return { v.x / l, v.y / l, v.z / l };
    }

    static Vec3 cross(Vec3 a, Vec3 b) {
        return { a.y * b.z - a.z * b.y,a.z * b.x - a.x * b.z,a.x * b.y - a.y * b.x };
    }

    void setUniformMat4(const char* name, const Mat4& m) {
        GLint loc = glGetUniformLocation(m_shader, name);
        if (loc != -1) glUniformMatrix4fv(loc, 1, GL_FALSE, m.m);
    }

    void updateMatrices() {
        if (!m_shader) return;
        glUseProgram(m_shader);

        if (m_shape == PreviewShape::Quad) {
            // Model with slight Y rotation for all shapes except quad
            Mat4 ident = identity();
            setUniformMat4("u_model", ident);
            setUniformMat4("u_view", ident);
            setUniformMat4("u_proj", ident);
            return;
        }

        // Compute camera position from yaw/pitch/distance
        float camX = m_distance * sinf(m_yaw) * cosf(m_pitch);
        float camY = m_distance * sinf(m_pitch);
        float camZ = m_distance * cosf(m_yaw) * cosf(m_pitch);

        // Model stays at origin 
        Mat4 model = identity();

        // View; pull camera back
        Mat4 view = lookAt({ camX, camY, camZ }, { 0, 0, 0 }, { 0, 1, 0 });

        // Projection; perspective for 3D shapes
        Mat4 proj = perspective(0.785f, 1.0f, 0.1f, 100.0f);

        setUniformMat4("u_model", model);
        setUniformMat4("u_view", view);
        setUniformMat4("u_proj", proj);

        // Set camera world position for fresnel and other lighting effects
        GLint camLoc = glGetUniformLocation(m_shader, "u_camPos");
        if (camLoc != -1)
            glUniform3f(camLoc, camX, camY, camZ);
    }

    // -------------------------------------------------------------------
    // Mesh generation

    void deleteMesh() {
        if (m_vao) { glDeleteVertexArrays(1, &m_vao); m_vao = 0; }
        if (m_vbo) { glDeleteBuffers(1, &m_vbo);      m_vbo = 0; }
        if (m_ebo) { glDeleteBuffers(1, &m_ebo);      m_ebo = 0; }
    }

    void buildMesh(PreviewShape shape) {
        deleteMesh();

        std::vector<Vertex>       verts;
        std::vector<unsigned int> indices;

        switch (shape) {
        case PreviewShape::Quad:   buildQuad(verts, indices);   break;
        case PreviewShape::Plane:  buildPlane(verts, indices);  break;
        case PreviewShape::Sphere: buildSphere(verts, indices); break;
        case PreviewShape::Cube:   buildCube(verts, indices);   break;
        }

        m_indexCount = (int)indices.size();

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);
        glGenBuffers(1, &m_ebo);

        glBindVertexArray(m_vao);

        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER,
            verts.size() * sizeof(Vertex),
            verts.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
            indices.size() * sizeof(unsigned int),
            indices.data(), GL_STATIC_DRAW);

        // position
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
            sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, position)));
        glEnableVertexAttribArray(0);

        // normal
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
            sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, normal)));
        glEnableVertexAttribArray(1);

        // uv
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE,
            sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, uv)));
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);
    }

    // Fullscreen quad — stays in NDC space, no MVP needed
    void buildQuad(std::vector<Vertex>& v, std::vector<unsigned int>& i) {
        v = {
            {{ -1, -1, 0 }, { 0, 0, 1 }, { 0, 0 }},
            {{  1, -1, 0 }, { 0, 0, 1 }, { 1, 0 }},
            {{  1,  1, 0 }, { 0, 0, 1 }, { 1, 1 }},
            {{ -1,  1, 0 }, { 0, 0, 1 }, { 0, 1 }},
        };
        i = { 0, 1, 2, 2, 3, 0 };
    }

    // Flat plane subdivided for a nicer 3/4 view
    void buildPlane(std::vector<Vertex>& v, std::vector<unsigned int>& idx) {
        const int   res = 32;
        const float size = 1.0f;

        for (int y = 0; y <= res; y++) {
            for (int x = 0; x <= res; x++) {
                float u = static_cast<float>(x) / res;
                float vv = static_cast<float>(y) / res;
                v.push_back({
                    { (u - 0.5f) * size * 2, 0.0f, (vv - 0.5f) * size * 2 },
                    { 0, 1, 0 },
                    { u, vv }
                    });
            }
        }

        for (int y = 0; y < res; y++) {
            for (int x = 0; x < res; x++) {
                int tl = y * (res + 1) + x;
                int tr = tl + 1;
                int bl = tl + (res + 1);
                int br = bl + 1;
                idx.insert(idx.end(), { static_cast<unsigned>(tl), static_cast<unsigned>(bl),
                                        static_cast<unsigned>(tr), static_cast<unsigned>(tr),
                                        static_cast<unsigned>(bl), static_cast<unsigned>(br) });
            }
        }
    }

    // UV sphere
    void buildSphere(std::vector<Vertex>& v, std::vector<unsigned int>& idx) {
        const int   stacks = 32;
        const int   slices = 32;
        const float radius = 1.0f;
        const float PI = 3.14159265f;

        for (int i = 0; i <= stacks; i++) {
            float phi = PI * (static_cast<float>(i) / stacks);
            for (int j = 0; j <= slices; j++) {
                float theta = 2.0f * PI * (static_cast<float>(j) / slices);
                float x = sinf(phi) * cosf(theta);
                float y = cosf(phi);
                float z = sinf(phi) * sinf(theta);
                float u = static_cast<float>(j) / slices;
                float vv = static_cast<float>(i) / stacks;
                v.push_back({
                    { x * radius, y * radius, z * radius },
                    { x, y, z },
                    { u, vv }
                    });
            }
        }

        for (int i = 0; i < stacks; i++) {
            for (int j = 0; j < slices; j++) {
                int tl = i * (slices + 1) + j;
                int tr = tl + 1;
                int bl = tl + (slices + 1);
                int br = bl + 1;
                idx.insert(idx.end(), { static_cast<unsigned>(tl), static_cast<unsigned>(bl),
                                        static_cast<unsigned>(tr), static_cast<unsigned>(tr),
                                        static_cast<unsigned>(bl), static_cast<unsigned>(br) });
            }
        }
    }

    // Cube with per-face UVs
    void buildCube(std::vector<Vertex>& v, std::vector<unsigned int>& idx) {
        // Each face: 4 verts, unique normals and UVs
        struct Face {
            Vec3 normal;
            Vertex verts[4];
        };

        const float s = 1.0f;
        std::vector<Face> faces = {
            // Front
            {{ 0, 0, 1 }, {{{ -s,-s, s},{0,0,1},{0,0 }},
            {{  s,-s, s},{0,0,1},{1,0 }},
            {{  s, s, s},{0,0,1},{1,1 }},
            {{ -s, s, s},{0,0,1},{0,1 }}}},
            // Back
            {{ 0, 0,-1 }, {{{  s,-s,-s},{0,0,-1},{0,0}},
            {{ -s,-s,-s},{0,0,-1},{1,0}},
            {{ -s, s,-s},{0,0,-1},{1,1}},
            {{  s, s,-s},{0,0,-1},{0,1}}}},
        	// Left
            {{-1, 0, 0 }, {{{ -s,-s,-s},{-1,0,0},{0,0}},
            {{ -s,-s, s},{-1,0,0},{1,0}},
            {{ -s, s, s},{-1,0,0},{1,1}},
            {{ -s, s,-s},{-1,0,0},{0,1}}}},
        	// Right
            {{ 1, 0, 0 }, {{{  s,-s, s},{1,0,0},{0,0}},
            {{  s,-s,-s},{1,0,0},{1,0}},
            {{  s, s,-s},{1,0,0},{1,1}},
            {{  s, s, s},{1,0,0},{0,1}}}},
        	// Top
            {{ 0, 1, 0 }, {{{ -s, s, s},{0,1,0},{0,0}},
            {{  s, s, s},{0,1,0},{1,0}},
            {{  s, s,-s},{0,1,0},{1,1}},
            {{ -s, s,-s},{0,1,0},{0,1}}}},
        	// Bottom
            {{ 0,-1, 0 }, {{{ -s,-s,-s},{0,-1,0},{0,0}},
            {{  s,-s,-s},{0,-1,0},{1,0}},
            {{  s,-s, s},{0,-1,0},{1,1}},
            {{ -s,-s, s},{0,-1,0},{0,1}}}},
        };

        for (auto& face : faces) {
            unsigned base = static_cast<unsigned>(v.size());
            for (auto& vert : face.verts) v.push_back(vert);
            idx.insert(idx.end(), { base,   base + 1, base + 2,
                                    base + 2, base + 3, base });
        }
    }

    // -------------------------------------------------------------------
    // Shader compilation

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

    // -------------------------------------------------------------------

    float m_yaw = 0.6f;  // initial Y rotation
    float m_pitch = -0.3f; // initial X rotation  
    float m_distance = 2.5f;  // camera distance
    GLuint       m_vao = 0;
    GLuint       m_vbo = 0;
    GLuint       m_ebo = 0;
    GLuint       m_shader = 0;
    int          m_indexCount = 0;
    PreviewShape m_shape = PreviewShape::Quad;
    std::string  m_lastError;
};