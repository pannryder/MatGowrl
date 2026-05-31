#pragma once
#include <string>

namespace gowrllib {
    namespace glsl {

        inline const std::string voronoi = R"glsl(

// Mirrors the feature point generation from noiseCore
// hash(cx, cy) and hash(cx+127, cy) mapped to [0,1]
float voronoi_featureX(int cx, int cy) {
    return fract(float(PERM[PERM[cx & 255] + (cy & 255)]) * (1.0 / 255.0));
}
float voronoi_featureY(int cx, int cy) {
    return fract(float(PERM[PERM[(cx + 127) & 255] + (cy & 255)]) * (1.0 / 255.0));
}

// Distance functions ・mirror VoronoiCalc enum
// 0 = Euclidean, 1 = Manhattan, 2 = Chebyshev
float voronoi_dist2(float dx, float dy, int calc) {
    if (calc == 1) return abs(dx) + abs(dy);
    if (calc == 2) return max(abs(dx), abs(dy));
    return sqrt(dx * dx + dy * dy); // Euclidean default
}

// Mirrors noiseCore(x, y, output, calc)
// output: 0=F1, 1=F2, 2=F2MinusF1, 3=Diagram
float voronoi_noise2(float x, float y, int output, int calc) {
    int xi = int(floor(x));
    int yi = int(floor(y));

    float f1 = 1e9;
    float f2 = 1e9;
    int   cx_closest = 0;
    int   cy_closest = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int cx = xi + dx;
            int cy = yi + dy;

            float fx = float(cx) + voronoi_featureX(cx, cy);
            float fy = float(cy) + voronoi_featureY(cx, cy);

            float distX = x - fx;
            float distY = y - fy;
            float dist  = voronoi_dist2(distX, distY, calc);

            if (dist < f1) {
                f2 = f1;
                f1 = dist;
                cx_closest = cx;
                cy_closest = cy;
            } else if (dist < f2) {
                f2 = dist;
            }
        }
    }

    if (output == 1) return clamp(f2, 0.0, 1.0);
    if (output == 2) return clamp(f2 - f1, 0.0, 1.0);
    if (output == 3) return fract(float(PERM[PERM[cx_closest & 255]
                                  + (cy_closest & 255)]) * (1.0 / 255.0));
    return clamp(f1, 0.0, 1.0); // F1 default
}

// Seed offset
vec2 voronoi_seedOffset2(int seed) {
    return vec2(
        float(seed) * 127.1 * 0.1 + 311.7 * 0.1,
        float(seed) * 269.5 * 0.1 + 183.3 * 0.1
    );
}

// Mirrors noiseFracCore(x, y, output, calc, octaves, persistence, detail)
float voronoi_frac2(float x, float y,
                    int output, int calc,
                    int octaves, float persistence,
                    float detail, int seed)
{
    vec2  offset    = voronoi_seedOffset2(seed);
    float res       = 0.0;
    float frequency = 1.0;
    float amplitude = 1.0;
    float maxValue  = 0.0;

    for (int i = 0; i < octaves; i++) {
        res      += voronoi_noise2((x + offset.x) * frequency,
                                   (y + offset.y) * frequency,
                                   output, calc) * amplitude;
        maxValue += amplitude;
        amplitude   *= persistence;
        frequency   *= detail;
    }
    return res / maxValue;
}

// Coord-based variants
float voronoi_noise2_at(vec2 coord, int output, int calc) {
    return voronoi_noise2(coord.x, coord.y, output, calc);
}

float voronoi_frac2_at(vec2 coord, int output, int calc,
                       int octaves, float persistence,
                       float detail, int seed)
{
    return voronoi_frac2(coord.x, coord.y, output, calc,
                         octaves, persistence, detail, seed);
}

)glsl";

    } // namespace glsl
} // namespace gowrllib