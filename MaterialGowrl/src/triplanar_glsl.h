#pragma once
#include <string>

namespace gowrllib {
    namespace glsl {

        inline const std::string triplanar = R"glsl(

// Triplanar blend weights from surface normal
// sharpness controls how hard the transitions are (4.0 is a good default)
vec3 triplanar_weights(vec3 n, float sharpness) {
    vec3 w = pow(abs(n), vec3(sharpness));
    return w / (w.x + w.y + w.z + 0.0001);
}

)glsl";

    } // namespace glsl
} // namespace gowrllib