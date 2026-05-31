#pragma once
#include <string>

namespace gowrllib {
    namespace glsl {

        inline const std::string perlin = R"glsl(
// Mirrors util::hash(x, y)
int perlin_hash(int x, int y) {
    return PERM[PERM[x & 255] + (y & 255)];
}

// Mirrors util::hash(x, y, z)
int perlin_hash(int x, int y, int z) {
    return PERM[PERM[PERM[x & 255] + (y & 255)] + (z & 255)];
}

// Mirrors util::fade
float perlin_fade(float t) {
    return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

// Mirrors util::grad 2D
float perlin_grad2(int hash, float x, float y) {
    switch (hash & 3) {
        case 0: return  x + y;
        case 1: return -x + y;
        case 2: return  x - y;
        case 3: return -x - y;
    }
    return 0.0;
}

// Mirrors util::grad 3D
float perlin_grad3(int hash, float x, float y, float z) {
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

// Mirrors noiseCore(x, y)
float perlin_noise2(float x, float y) {
    int xi = int(floor(x));
    int yi = int(floor(y));

    float xf = x - float(xi);
    float yf = y - float(yi);

    float u = perlin_fade(xf);
    float v = perlin_fade(yf);

    int aa = perlin_hash(xi,     yi    );
    int ab = perlin_hash(xi,     yi + 1);
    int ba = perlin_hash(xi + 1, yi    );
    int bb = perlin_hash(xi + 1, yi + 1);

    return mix(
        mix(perlin_grad2(aa, xf,        yf       ),
            perlin_grad2(ba, xf - 1.0,  yf       ), u),
        mix(perlin_grad2(ab, xf,        yf - 1.0 ),
            perlin_grad2(bb, xf - 1.0,  yf - 1.0 ), u),
        v);
}

// Mirrors noiseCore(x, y, z)
float perlin_noise3(float x, float y, float z) {
    int xi = int(floor(x));
    int yi = int(floor(y));
    int zi = int(floor(z));

    float xf = x - float(xi);
    float yf = y - float(yi);
    float zf = z - float(zi);

    float u = perlin_fade(xf);
    float v = perlin_fade(yf);
    float w = perlin_fade(zf);

    int aaa = perlin_hash(xi,     yi,     zi    );
    int aab = perlin_hash(xi,     yi,     zi + 1);
    int aba = perlin_hash(xi,     yi + 1, zi    );
    int abb = perlin_hash(xi,     yi + 1, zi + 1);
    int baa = perlin_hash(xi + 1, yi,     zi    );
    int bab = perlin_hash(xi + 1, yi,     zi + 1);
    int bba = perlin_hash(xi + 1, yi + 1, zi    );
    int bbb = perlin_hash(xi + 1, yi + 1, zi + 1);

    float x1 = mix(perlin_grad3(aaa, xf,       yf,       zf      ),
                   perlin_grad3(baa, xf - 1.0, yf,       zf      ), u);
    float x2 = mix(perlin_grad3(aba, xf,       yf - 1.0, zf      ),
                   perlin_grad3(bba, xf - 1.0, yf - 1.0, zf      ), u);
    float y1 = mix(x1, x2, v);

    x1 = mix(perlin_grad3(aab, xf,       yf,       zf - 1.0),
             perlin_grad3(bab, xf - 1.0, yf,       zf - 1.0), u);
    x2 = mix(perlin_grad3(abb, xf,       yf - 1.0, zf - 1.0),
             perlin_grad3(bbb, xf - 1.0, yf - 1.0, zf - 1.0), u);
    float y2 = mix(x1, x2, v);

    return mix(y1, y2, w);
}

// Seed offset ・mirrors util::seedOffset
vec2 perlin_seedOffset2(int seed) {
    return vec2(
        float(seed) * 127.1 * 0.1 + 311.7 * 0.1,
        float(seed) * 269.5 * 0.1 + 183.3 * 0.1
    );
}

vec3 perlin_seedOffset3(int seed) {
    return vec3(
        float(seed) * 127.1 * 0.1 + 311.7 * 0.1,
        float(seed) * 269.5 * 0.1 + 183.3 * 0.1,
        float(seed) * 419.2 * 0.1 + 371.9 * 0.1
    );
}

// Mirrors noiseFracCore(x, y, ...) ・2D fractal
float perlin_frac2(float x, float y,
                   int octaves, float persistence,
                   float detail, int seed)
{
    vec2 offset = perlin_seedOffset2(seed);
    float res       = 0.0;
    float frequency = 1.0;
    float amplitude = 1.0;
    float maxValue  = 0.0;

    for (int i = 0; i < octaves; i++) {
        res      += perlin_noise2((x + offset.x) * frequency,
                                  (y + offset.y) * frequency) * amplitude;
        maxValue += amplitude;
        amplitude   *= persistence;
        frequency   *= detail;
    }
    return res / maxValue;
}

// Mirrors noiseFracCore(x, y, z, ...) ・3D fractal
float perlin_frac3(float x, float y, float z,
                   int octaves, float persistence,
                   float detail, int seed)
{
    vec3 offset = perlin_seedOffset3(seed);
    float res       = 0.0;
    float frequency = 1.0;
    float amplitude = 1.0;
    float maxValue  = 0.0;

    for (int i = 0; i < octaves; i++) {
        res      += perlin_noise3((x + offset.x) * frequency,
                                  (y + offset.y) * frequency,
                                  (z + offset.z) * frequency) * amplitude;
        maxValue += amplitude;
        amplitude   *= persistence;
        frequency   *= detail;
    }
    return res / maxValue;
}

// Normalised convenience variants ・mirrors noiseNorm / noiseFracNorm
float perlin_frac2_norm(float x, float y,
                        int octaves, float persistence,
                        float detail, int seed)
{
    return perlin_frac2(x, y, octaves, persistence, detail, seed) * 0.5 + 0.5;
}

float perlin_frac3_norm(float x, float y, float z,
                        int octaves, float persistence,
                        float detail, int seed)
{
    return perlin_frac3(x, y, z, octaves, persistence, detail, seed) * 0.5 + 0.5;
}

// Coord-based variants
float perlin_noise2_at(vec2 coord) {
    return perlin_noise2(coord.x, coord.y);
}

float perlin_frac2_norm_at(vec2 coord, int octaves, float persistence,
                            float detail, int seed)
{
    return perlin_frac2_norm(coord.x, coord.y, octaves, persistence,
                             detail, seed);
}

float perlin_noise3_at(vec3 coord) {
    return perlin_noise3(coord.x, coord.y, coord.z);
}

float perlin_frac3_norm_at(vec3 coord, int octaves, float persistence,
                            float detail, int seed)
{
    return perlin_frac3_norm(coord.x, coord.y, coord.z, octaves,
                             persistence, detail, seed);
}

)glsl";

    } // namespace glsl
} // namespace gowrllib