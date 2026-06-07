#pragma once
#include <string>

namespace gowrllib {
    namespace glsl {

        inline const std::string sdf = R"glsl(

// --- SDF Primitives ---
// All return negative inside, positive outside

float sdf_sphere(vec3 pos, float radius) {
    return length(pos) - radius;
}

float sdf_box(vec3 pos, vec3 halfExtents) {
    vec3 q = abs(pos) - halfExtents;
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0);
}

float sdf_capsule(vec3 pos, float height, float radius) {
    vec3 p = pos;
    p.y -= clamp(p.y, 0.0, height);
    return length(p) - radius;
}

float sdf_torus(vec3 pos, float majorRadius, float minorRadius) {
    vec2 q = vec2(length(pos.xz) - majorRadius, pos.y);
    return length(q) - minorRadius;
}

// --- SDF Operations ---

float sdf_union(float a, float b) {
    return min(a, b);
}

float sdf_intersect(float a, float b) {
    return max(a, b);
}

// Subtract b from a
float sdf_subtract(float a, float b) {
    return max(a, -b);
}

// Smooth blend between two shapes — k controls blend radius
float sdf_smooth_union(float a, float b, float k) {
    float h = clamp(0.5 + 0.5 * (b - a) / k, 0.0, 1.0);
    return mix(b, a, h) - k * h * (1.0 - h);
}

float sdf_smooth_intersect(float a, float b, float k) {
    float h = clamp(0.5 - 0.5 * (b - a) / k, 0.0, 1.0);
    return mix(b, a, h) + k * h * (1.0 - h);
}

float sdf_smooth_subtract(float a, float b, float k) {
    float h = clamp(0.5 - 0.5 * (a + b) / k, 0.0, 1.0);
    return mix(a, -b, h) + k * h * (1.0 - h);
}

)glsl";

    } // namespace glsl
} // namespace gowrllib