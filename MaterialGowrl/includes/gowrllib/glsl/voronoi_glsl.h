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

float voronoi_featureX3(int cx, int cy, int cz) {
    return fract(float(PERM[PERM[PERM[cx & 255] + (cy & 255)] + (cz & 255)]) * (1.0 / 255.0));
}

float voronoi_featureY3(int cx, int cy, int cz) {
    return fract(float(PERM[PERM[PERM[(cx + 127) & 255] + (cy & 255)] + (cz & 255)]) * (1.0 / 255.0));
}

float voronoi_featureZ3(int cx, int cy, int cz) {
    return fract(float(PERM[PERM[PERM[cx & 255] + ((cy + 127) & 255)] + (cz & 255)]) * (1.0 / 255.0));
}

// Distance functions ・mirror VoronoiCalc enum
// 0 = Euclidean, 1 = Manhattan, 2 = Chebyshev, 3 =  Minkowski
float voronoi_dist2(float dx, float dy, int calc, float mE) {
    if (calc == 1) return abs(dx) + abs(dy);
    if (calc == 2) return max(abs(dx), abs(dy));
	if (calc == 3) return pow(pow(abs(dx), mE) + pow(abs(dy), mE), 1.0 / mE);
    return sqrt(dx * dx + dy * dy); // Euclidean default
}

float voronoi_dist3(float dx, float dy, float dz, int calc, float mE) {
    if (calc == 1) return abs(dx) + abs(dy) + abs(dz);
    if (calc == 2) return max(max(abs(dx), abs(dz)),max(abs(dy), abs(dz)));
	if (calc == 3) return pow(pow(abs(dx), mE) + pow(abs(dy), mE) + pow(abs(dz), mE), 1.0 / mE);
    return sqrt(dx * dx + dy * dy + dz * dz); // Euclidean default
}

// Mirrors noiseCore(x, y, output, calc)
// output: 0=F1, 1=F2, 2=F2MinusF1, 3=Diagram
float voronoi_noise2(float x, float y, float jitter, float mE, int vout, int calc) {
    int xi = int(floor(x));
    int yi = int(floor(y));
    float f1 = 1e9;
    float f2 = 1e9;
    int cx_closest = 0;
    int cy_closest = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int cx = xi + dx;
            int cy = yi + dy;
            float fx = float(cx) + 0.5 + (voronoi_featureX(cx, cy) - 0.5) * jitter;
            float fy = float(cy) + 0.5 + (voronoi_featureY(cx, cy) - 0.5) * jitter;
            float distX = x - fx;
            float distY = y - fy;
            float dist  = voronoi_dist2(distX, distY, calc, mE);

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

    if (vout == 1) return clamp(f2, 0.0, 1.0);
    if (vout == 2) return clamp(f2 - f1, 0.0, 1.0);
    if (vout == 3) return fract(float(PERM[PERM[cx_closest & 255]
                              + (cy_closest & 255)]) * (1.0 / 255.0));
    return clamp(f1, 0.0, 1.0);
}

float voronoi_noise3(float x, float y, float z, float jitter, float mE, int vout, int calc) {
    int xi = int(floor(x));
    int yi = int(floor(y));
	int zi = int(floor(z));
    float f1 = 1e9;
    float f2 = 1e9;
    int cx_closest = 0;
    int cy_closest = 0;
	int cz_closest = 0;
	for (int dz = -1; dz <= 1; dz++){
		for (int dy = -1; dy <= 1; dy++) {
			for (int dx = -1; dx <= 1; dx++) {
				int cx = xi + dx;
				int cy = yi + dy;
				int cz = zi + dz;
				float fx = float(cx) + 0.5 + (voronoi_featureX3(cx, cy, cz) - 0.5) * jitter;
				float fy = float(cy) + 0.5 + (voronoi_featureY3(cx, cy, cz) - 0.5) * jitter;
				float fz = float(cz) + 0.5 + (voronoi_featureZ3(cx, cy, cz) - 0.5) * jitter;
				
				float distX = x - fx;
				float distY = y - fy;
				float distZ = z - fz;
				float dist  = voronoi_dist3(distX, distY, distZ, calc, mE);

				if (dist < f1) {
					f2 = f1;
					f1 = dist;
					cx_closest = cx;
					cy_closest = cy;
					cz_closest = cz;
				} else if (dist < f2) {
					f2 = dist;
				}
			}
		}
	}

    if (vout == 1) return clamp(f2, 0.0, 1.0);
    if (vout == 2) return clamp(f2 - f1, 0.0, 1.0);
    if (vout == 3) return fract(float(PERM[PERM[PERM[cx_closest & 255] + (cy_closest & 255)] + (cz_closest & 255)]) * (1.0 / 255.0));
    return clamp(f1, 0.0, 1.0);
}

// Seed offset
vec2 voronoi_seedOffset2(int seed) {
    return vec2(
        float(seed) * 127.1 * 0.1 + 311.7 * 0.1,
        float(seed) * 269.5 * 0.1 + 183.3 * 0.1
    );
}

vec3 voronoi_seedOffset3(int seed) {
    return vec3(
        float(seed) * 127.1 * 0.1 + 311.7 * 0.1,
        float(seed) * 269.5 * 0.1 + 183.3 * 0.1,
		float(seed) * 419.2 * 0.1 + 371.9 * 0.1
    );
}

// Mirrors noiseFracCore(x, y, output, calc, octaves, persistence, detail)
float voronoi_frac2(float x, float y, float jitter, float mE,
                    int vout, int calc,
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
                                   jitter, mE, vout, calc) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= detail;
    }
    return res / maxValue;
}

float voronoi_frac3(float x, float y, float z, float jitter, float mE,
                    int vout, int calc,
                    int octaves, float persistence,
                    float detail, int seed)
{
    vec3  offset    = voronoi_seedOffset3(seed);
    float res       = 0.0;
    float frequency = 1.0;
    float amplitude = 1.0;
    float maxValue  = 0.0;

    for (int i = 0; i < octaves; i++) {
        res      += voronoi_noise3((x + offset.x) * frequency,
                                   (y + offset.y) * frequency,
								   (z + offset.z) * frequency,
                                   jitter, mE, vout, calc) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= detail;
    }
    return res / maxValue;
}

// Coord-based variants
float voronoi_noise2_at(vec2 coord, float jitter, float mE, int vout, int calc) {
    return voronoi_noise2(coord.x, coord.y, jitter, mE, vout, calc);
}


float voronoi_frac2_at(vec2 coord, float jitter, float mE, int vout, int calc,
                       int octaves, float persistence,
                       float detail, int seed)
{
    return voronoi_frac2(coord.x, coord.y, jitter, mE, vout, calc,
                         octaves, persistence, detail, seed);
}

float voronoi_noise3_at(vec3 coord, float jitter, float mE, int vout, int calc) {
    return voronoi_noise3(coord.x, coord.y, coord.z, jitter, mE, vout, calc);
}

float voronoi_frac3_at(vec3 coord, float jitter, float mE, int vout, int calc,
                       int octaves, float persistence,
                       float detail, int seed)
{
    return voronoi_frac3(coord.x, coord.y, coord.z, jitter, mE, vout, calc,
                         octaves, persistence, detail, seed);
}

)glsl";

    } // namespace glsl
} // namespace gowrllib