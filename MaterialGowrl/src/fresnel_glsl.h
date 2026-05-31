#pragma once
#include <string>

namespace gowrllib {
    namespace glsl {

        inline const std::string fresnel = R"glsl(

uniform vec3 u_camPos;

// Fresnel factor — 1.0 at silhouette edges, 0.0 facing camera
// power controls falloff sharpness
float fresnel_factor(float power) {
    vec3  viewDir = normalize(u_camPos - fragPos);
    float facing  = dot(normalize(normal), viewDir);
    return pow(clamp(1.0 - facing, 0.0, 1.0), power);
}

)glsl";

    } // namespace glsl
} // namespace gowrllib