#pragma once
#include <string>

namespace gowrllib {
    namespace glsl {

        inline const std::string simplex = R"glsl(

// Simplex skewing factors
const float SIMPLEX_F2 = 0.366025403;
const float SIMPLEX_G2 = 0.211324865;
const float SIMPLEX_F3 = 0.333333333;
const float SIMPLEX_G3 = 0.166666667;

// Mirrors util::grad 2D
float simplex_grad2(int hash, float x, float y) {
    switch (hash & 3) {
        case 0: return  x + y;
        case 1: return -x + y;
        case 2: return  x - y;
        case 3: return -x - y;
    }
    return 0.0;
}

// Mirrors util::grad 3D
float simplex_grad3(int hash, float x, float y, float z) {
    switch (hash & 15) {
        case  0: return  x + y;
        case  1: return -x + y;
        case  2: return  x - y;
        case  3: return -x - y;
        case  4: return  x + z;
        case  5: return -x + z;
        case  6: return  x - z;
        case  7: return -x - z;
        case  8: return  y + z;
        case  9: return -y + z;
        case 10: return  y - z;
        case 11: return -y - z;
        case 12: return  x + y;
        case 13: return -x + y;
        case 14: return -y + z;
        case 15: return -y - z;
    }
    return 0.0;
}

// Mirrors contribution(gi, x, y)
float simplex_contribution2(int gi, float x, float y) {
    float t = 0.5 - x * x - y * y;
    if (t < 0.0) return 0.0;
    t *= t;
    return t * t * simplex_grad2(gi, x, y);
}

// Mirrors contribution(gi, x, y, z)
float simplex_contribution3(int gi, float x, float y, float z) {
    float t = 0.6 - x * x - y * y - z * z;
    if (t < 0.0) return 0.0;
    t *= t;
    return t * t * simplex_grad3(gi, x, y, z);
}

// Mirrors noiseCore(x, y)
float simplex_noise2(float x, float y) {
    float s  = (x + y) * SIMPLEX_F2;
    int   i  = int(floor(x + s));
    int   j  = int(floor(y + s));
    float t  = float(i + j) * SIMPLEX_G2;
    float X0 = float(i) - t;
    float Y0 = float(j) - t;
    float x0 = x - X0;
    float y0 = y - Y0;

    int i1, j1;
    if (x0 > y0) { i1 = 1; j1 = 0; }
    else         { i1 = 0; j1 = 1; }

    float x1 = x0 - float(i1) + SIMPLEX_G2;
    float y1 = y0 - float(j1) + SIMPLEX_G2;
    float x2 = x0 - 1.0 + 2.0 * SIMPLEX_G2;
    float y2 = y0 - 1.0 + 2.0 * SIMPLEX_G2;

    int gi0 = PERM[PERM[i & 255] + (j & 255)];
    int gi1 = PERM[PERM[(i + i1) & 255] + ((j + j1) & 255)];
    int gi2 = PERM[PERM[(i + 1) & 255] + ((j + 1) & 255)];

    return 45.23065 * (simplex_contribution2(gi0, x0, y0)
                     + simplex_contribution2(gi1, x1, y1)
                     + simplex_contribution2(gi2, x2, y2));
}

// Mirrors noiseCore(x, y, z)
float simplex_noise3(float x, float y, float z) {
    float s  = (x + y + z) * SIMPLEX_F3;
    int   i  = int(floor(x + s));
    int   j  = int(floor(y + s));
    int   k  = int(floor(z + s));
    float t  = float(i + j + k) * SIMPLEX_G3;
    float X0 = float(i) - t;
    float Y0 = float(j) - t;
    float Z0 = float(k) - t;
    float x0 = x - X0;
    float y0 = y - Y0;
    float z0 = z - Z0;

    int i1, j1, k1, i2, j2, k2;
    if (x0 >= y0) {
        if      (y0 >= z0) { i1=1; j1=0; k1=0; i2=1; j2=1; k2=0; }
        else if (x0 >= z0) { i1=1; j1=0; k1=0; i2=1; j2=0; k2=1; }
        else               { i1=0; j1=0; k1=1; i2=1; j2=0; k2=1; }
    } else {
        if      (y0 < z0)  { i1=0; j1=0; k1=1; i2=0; j2=1; k2=1; }
        else if (x0 < z0)  { i1=0; j1=1; k1=0; i2=0; j2=1; k2=1; }
        else               { i1=0; j1=1; k1=0; i2=1; j2=1; k2=0; }
    }

    float x1 = x0 - float(i1) + SIMPLEX_G3;
    float y1 = y0 - float(j1) + SIMPLEX_G3;
    float z1 = z0 - float(k1) + SIMPLEX_G3;
    float x2 = x0 - float(i2) + 2.0 * SIMPLEX_G3;
    float y2 = y0 - float(j2) + 2.0 * SIMPLEX_G3;
    float z2 = z0 - float(k2) + 2.0 * SIMPLEX_G3;
    float x3 = x0 - 1.0 + 3.0 * SIMPLEX_G3;
    float y3 = y0 - 1.0 + 3.0 * SIMPLEX_G3;
    float z3 = z0 - 1.0 + 3.0 * SIMPLEX_G3;

    int gi0 = PERM[PERM[PERM[i & 255] + (j & 255)] + (k & 255)];
    int gi1 = PERM[PERM[PERM[(i+i1)&255]+((j+j1)&255)]+((k+k1)&255)];
    int gi2 = PERM[PERM[PERM[(i+i2)&255]+((j+j2)&255)]+((k+k2)&255)];
    int gi3 = PERM[PERM[PERM[(i+1) &255]+((j+1) &255)]+((k+1) &255)];

    return 32.0 * (simplex_contribution3(gi0, x0, y0, z0)
                 + simplex_contribution3(gi1, x1, y1, z1)
                 + simplex_contribution3(gi2, x2, y2, z2)
                 + simplex_contribution3(gi3, x3, y3, z3));
}

// Seed offset
vec2 simplex_seedOffset2(int seed) {
    return vec2(
        float(seed) * 127.1 * 0.1 + 311.7 * 0.1,
        float(seed) * 269.5 * 0.1 + 183.3 * 0.1
    );
}

vec3 simplex_seedOffset3(int seed) {
    return vec3(
        float(seed) * 127.1 * 0.1 + 311.7 * 0.1,
        float(seed) * 269.5 * 0.1 + 183.3 * 0.1,
        float(seed) * 419.2 * 0.1 + 371.9 * 0.1
    );
}

// Mirrors noiseFracCore(x, y, ...) normalised
float simplex_frac2_norm(float x, float y,
                         int octaves, float persistence,
                         float detail, int seed)
{
    vec2  offset    = simplex_seedOffset2(seed);
    float res       = 0.0;
    float frequency = 1.0;
    float amplitude = 1.0;
    float maxValue  = 0.0;

    for (int i = 0; i < octaves; i++) {
        res      += simplex_noise2((x + offset.x) * frequency,
                                   (y + offset.y) * frequency) * amplitude;
        maxValue += amplitude;
        amplitude   *= persistence;
        frequency   *= detail;
    }
    return (res / maxValue) * 0.5 + 0.5;
}

// Mirrors noiseFracCore(x, y, z, ...) normalised
float simplex_frac3_norm(float x, float y, float z,
                         int octaves, float persistence,
                         float detail, int seed)
{
    vec3  offset    = simplex_seedOffset3(seed);
    float res       = 0.0;
    float frequency = 1.0;
    float amplitude = 1.0;
    float maxValue  = 0.0;

    for (int i = 0; i < octaves; i++) {
        res      += simplex_noise3((x + offset.x) * frequency,
                                   (y + offset.y) * frequency,
                                   (z + offset.z) * frequency) * amplitude;
        maxValue += amplitude;
        amplitude   *= persistence;
        frequency   *= detail;
    }
    return (res / maxValue) * 0.5 + 0.5;
}

// Coord-based variants
float simplex_noise2_at(vec2 coord) {
    return simplex_noise2(coord.x, coord.y);
}

float simplex_frac2_norm_at(vec2 coord, int octaves, float persistence,
                             float detail, int seed)
{
    return simplex_frac2_norm(coord.x, coord.y, octaves, persistence,
                              detail, seed);
}

float simplex_noise3_at(vec3 coord) {
    return simplex_noise3(coord.x, coord.y, coord.z);
}

float simplex_frac3_norm_at(vec3 coord, int octaves, float persistence,
                             float detail, int seed)
{
    return simplex_frac3_norm(coord.x, coord.y, coord.z, octaves,
                              persistence, detail, seed);
}

)glsl";

    } // namespace glsl
} // namespace gowrllib