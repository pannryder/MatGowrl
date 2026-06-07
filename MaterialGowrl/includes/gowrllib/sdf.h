#pragma once
#include "utilities/gowrlmath.h"

namespace gowrllib {

    class SDF {
    public:

        //////////////////
        /// Primitives ///////////////
        /// all centered at origin ///
        //////////////////////////////

        static float sphere(float px, float py, float pz, float radius) {
            return util::fastSqrt(px * px + py * py + pz * pz) - radius;
        }

        static float box(float px, float py, float pz,
            float hx, float hy, float hz) {
            float qx = util::fastAbs(px) - hx;
            float qy = util::fastAbs(py) - hy;
            float qz = util::fastAbs(pz) - hz;
            float mx = util::fastMax(qx, 0.0f);
            float my = util::fastMax(qy, 0.0f);
            float mz = util::fastMax(qz, 0.0f);
            return util::fastSqrt(mx * mx + my * my + mz * mz)
                + util::fastMin(util::fastMax(qx, util::fastMax(qy, qz)), 0.0f);
        }

        static float capsule(float px, float py, float pz,
            float height, float radius) {
            float cy = util::fastMax(0.0f, util::fastMin(py, height));
            float dx = px, dy = py - cy, dz = pz;
            return util::fastSqrt(dx * dx + dy * dy + dz * dz) - radius;
        }

        static float torus(float px, float py, float pz,
            float majorR, float minorR) {
            float q0 = util::fastSqrt(px * px + pz * pz) - majorR;
            return util::fastSqrt(q0 * q0 + py * py) - minorR;
        }

        //////////////////////////
        /// Boolean operations ///
        //////////////////////////

        static float unionOp(float a, float b) {
            return util::fastMin(a, b);
        }

        static float intersectOp(float a, float b) {
            return util::fastMax(a, b);
        }

        static float subtractOp(float a, float b) {
            return util::fastMax(a, -b);
        }

        ////////////////////////////
        /// Smoothing operations ///
        ////////////////////////////
        
        static float smoothUnion(float a, float b, float k) {
            float h = util::fastMax(0.0f, util::fastMin(1.0f,
                0.5f + 0.5f * (b - a) / k));
            return a * h + b * (1.0f - h) - k * h * (1.0f - h);
        }

        static float smoothIntersect(float a, float b, float k) {
            float h = util::fastMax(0.0f, util::fastMin(1.0f,
                0.5f - 0.5f * (b - a) / k));
            return a * h + b * (1.0f - h) + k * h * (1.0f - h);
        }

        static float smoothSubtract(float a, float b, float k) {
            float h = util::fastMax(0.0f, util::fastMin(1.0f,
                0.5f - 0.5f * (a + b) / k));
            return a * (1.0f - h) + (-b) * h + k * h * (1.0f - h);
        }

        //////////////////////////
        /// Density conversion //////////////////////////////////////////////
        /// Maps SDF to a density value in [0, 1]                         ///
        /// Inside the shape (SDF < 0) gives positive density             ///
        /// Scale controls how sharply density falls off near the surface ///
        /////////////////////////////////////////////////////////////////////

        static float toDensity(float sdfValue, float scale = 5.0f) {
            float d = -sdfValue * scale;
            return d < 0.0f ? 0.0f : (d > 1.0f ? 1.0f : d);
        }
    };

} // namespace gowrllib