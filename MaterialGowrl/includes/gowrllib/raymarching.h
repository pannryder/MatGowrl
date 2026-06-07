#pragma once
#include <functional>
#include "sdf.h"

namespace gowrllib {

    // Result of a ray march
    struct MarchResult {
        float density = 0.0f;   // accumulated density [0, 1]
        float distance = 1.0f;  // normalised distance to first threshold

        // crossing [0, 1] (1.0 means no hit)
        bool  hit = false;
    };

    class RayMarch {
    public:
        ///////////////////////////
        /// Density field march //////////////////////////////////////////////////
        /// accumulates density along the ray                                  ///           
        /// densityFn: any callable float(x, y, z) returning density in [0, 1] ///
        //////////////////////////////////////////////////////////////////////////

        static MarchResult density(
            float ox, float oy, float oz,   // ray origin
            float dx, float dy, float dz,   // ray direction (should be normalised)
            std::function<float(float, float, float)> densityFn,
            int   steps = 64,
            float stepSize = 0.05f,
            float maxDist = 3.0f,
            float densityScale = 1.0f)
        {
            MarchResult result;
            float acc = 0.0f;

            for (int i = 0; i < steps; i++) {
                float t = i * stepSize;
                if (t > maxDist || acc >= 0.99f) break;

                float px = ox + dx * t;
                float py = oy + dy * t;
                float pz = oz + dz * t;

                float d = densityFn(px, py, pz) * densityScale * stepSize;
                acc += d * (1.0f - acc);
            }

            result.density = acc < 1.0f ? acc : 1.0f;
            return result;
        }

        ///////////////////////
        /// SDF field march //////////////////////
        /// converts SDF to density internally ///
        //////////////////////////////////////////
        
        static MarchResult sdfField(
            float ox, float oy, float oz,
            float dx, float dy, float dz,
            std::function<float(float, float, float)> sdfFn,
            int   steps = 64,
            float stepSize = 0.05f,
            float maxDist = 3.0f,
            float sdfScale = 5.0f,
            float densityScale = 1.0f)
        {
            auto densityFn = [&](float px, float py, float pz) -> float {
                return SDF::toDensity(sdfFn(px, py, pz), sdfScale);
                };
            return density(ox, oy, oz, dx, dy, dz, densityFn,
                steps, stepSize, maxDist, densityScale);
        }

        //////////////////////
        /// Distance march ////////////////////////////////////////////
        /// returns normalised distance to first threshold crossing ///
        /// 0.0 = at ray origin, 1.0 = max distance or no hit       ///
        ///////////////////////////////////////////////////////////////
        
        static float distanceTo(
            float ox, float oy, float oz,
            float dx, float dy, float dz,
            std::function<float(float, float, float)> densityFn,
            int   steps = 64,
            float stepSize = 0.05f,
            float maxDist = 3.0f,
            float threshold = 0.1f)
        {
            for (int i = 0; i < steps; i++) {
                float t = i * stepSize;
                if (t > maxDist) break;

                float px = ox + dx * t;
                float py = oy + dy * t;
                float pz = oz + dz * t;

                if (densityFn(px, py, pz) >= threshold)
                    return t / maxDist;
            }
            return 1.0f;
        }

        ///////////////////
        /// Convenience ///////////////////////////////////////
        /// March a sphere SDF using the SDF class directly ///
        ///////////////////////////////////////////////////////
        
        static MarchResult sphere(
            float ox, float oy, float oz,
            float dx, float dy, float dz,
            float radius,
            int steps = 64, float stepSize = 0.05f, float maxDist = 3.0f)
        {
            return sdfField(ox, oy, oz, dx, dy, dz,
                [radius](float px, float py, float pz) {
                    return SDF::sphere(px, py, pz, radius);
                },
                steps, stepSize, maxDist);
        }
    };

} // namespace gowrllib