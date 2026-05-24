#pragma once
#include "utilities/gowrlmath.h"
#include "utilities/gowrlhash.h"

namespace gowrllib
{
	class Simplex
	{
		// Skewing and unskewing factors
		static constexpr float F2 = 0.366025403f; // F2 = (sqrt(3) - 1) / 2
		static constexpr float G2 = 0.211324865f; // G2 = (3 - sqrt(3)) / 6   = F2 / (1 + 2 * K)
		static constexpr float F3 = 1.0f / 3.0f;
		static constexpr float G3 = 1.0f / 6.0f;

		static float contribution(int gi, float x, float y) {
			float t = 0.5f - x * x - y * y;
			if (t < 0.0f) return 0.0f;
			t *= t;
			return t * t * util::grad(gi, x, y);
		}

		static float contribution(int gi, float x, float y, float z)
		{
			float t = 0.6f - x * x - y * y - z * z;
			if (t < 0) return 0.0f;
			t *= t;
			return t * t * util::grad(gi, x, y, z);
		}

	public:

		/////////////////////////////
		/// Variants with seeding ////////////////////////////////////////////////////////////
		/// Versions of the noise generations with seeds to create variants when generated ///
		//////////////////////////////////////////////////////////////////////////////////////

		// -- Base 2D with seeds --
		static float noise(float x, float y, int seed = 0) {
			float sx, sy;
			util::seedOffset(seed, sx, sy);
			return noiseCore(x + sx, y + sy);
		}

		// -- Base 3D with seeds --
		static float noise(float x, float y, float z, int seed = 0) {
			float sx, sy, sz;
			util::seedOffset(seed, sx, sy, sz);
			return noiseCore(x + sx, y + sy, z + sz);
		}

		// -- Fractal 2D with seeds --
		static float noiseFrac(float x, float y,
			int octaves = 4, float persistence = 2.0f,
			float detail = 0.5f, int seed = 0)
		{
			float sx, sy;
			util::seedOffset(seed, sx, sy);
			return noiseFracCore(x + sx, y + sy, octaves, persistence, detail);
		}

		// -- Fractal 3D with seeds --
		static float noiseFrac(float x, float y, float z,
			int octaves = 4, float persistence = 2.0f,
			float detail = 0.5f, int seed = 0)
		{
			float sx, sy, sz;
			util::seedOffset(seed, sx, sy, sz);
			return noiseFracCore(x + sx, y + sy, z + sz, octaves, persistence, detail);
		}

		///////////////////////////
		/// Normalized variants /////////////////////////////
		/// Remaps [-1, 1] output to [0, 1]				  ///
		/// Added for convenience with texture generation ///
		/////////////////////////////////////////////////////

		static float noiseNorm(float x, float y, int seed = 0) {
			return noise(x, y, seed) * 0.5f + 0.5f;
		}

		static float noiseNorm(float x, float y, float z, int seed = 0) {
			return noise(x, y, z, seed) * 0.5f + 0.5f;
		}

		static float noiseFracNorm(float x, float y,
			int octaves = 4, float persistence = 2.0f,
			float detail = 0.5f, int seed = 0)
		{
			return noiseFrac(x, y, octaves, persistence, detail, seed) * 0.5f + 0.5f;
		}

		static float noiseFracNorm(float x, float y, float z,
			int octaves = 4, float persistence = 2.0f,
			float detail = 0.5f, int seed = 0)
		{
			return noiseFrac(x, y, z, octaves, persistence, detail, seed) * 0.5f + 0.5f;
		}

	private:

		// -- CORE GEN MATH FUNCTIONS --

		////////////////////////
		/// 2D Simplex Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		static float noiseCore(float x, float y)
		{
			// Skew input space to determine cell location
			float s = (x + y) * F2;
			float xs = x + s;
			float ys = y + s;
			int32_t i = util::fastFloor(xs);
			int32_t j = util::fastFloor(ys);

			// Unskew origin back into xy space
			float t = static_cast<float>(i + j) * G2;
			float X0 = i - t;
			float Y0 = j - t;

			// Distances from cell origin
			float x0 = x - X0;
			float y0 = y - Y0;

			// Offsets for middle corner of simplex in ij coords
			int32_t i1, j1;
			if (x0 > y0)
			{
				i1 = 1;
				j1 = 0;
			}
			else
			{
				i1 = 0;
				j1 = 1;
			}

			float x1 = x0 - i1 + G2;
			float y1 = y0 - j1 + G2;
			float x2 = x0 - 1.0f + 2.0f * G2;
			float y2 = y0 - 1.0f + 2.0f * G2;

			// Figure out hashed gradient indices of the corners
			int gi0 = util::hash(i, j);
			int gi1 = util::hash((i + i1), (j + j1));
			int gi2 = util::hash((i + 1), (j + 1));


			// Calculate contributions from corners
			float n0 = contribution(gi0, x0, y0);
			float n1 = contribution(gi1, x1, y1);
			float n2 = contribution(gi2, x2, y2);

			// Combine contributions to get final noise
			return 45.23065f * (n0 + n1 + n2);

		}

		////////////////////////
		/// 3D Simplex Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		static float noiseCore(float x, float y, float z)
		{

			// Skew input space to determine cell location
			float s = (x + y + z) * F3;
			int i = util::fastFloor(x + s);
			int j = util::fastFloor(y + s);
			int k = util::fastFloor(z + s);
			float t = (i + j + k) * G3;

			// Unskew origin back into xyz space
			float X0 = i - t;
			float Y0 = j - t;
			float Z0 = k - t;

			// Distances from cell origin
			float x0 = x - X0;
			float y0 = y - Y0;
			float z0 = z - Z0;

			// Offsets for second corner of simplex in ijk coords
			int i1, j1, k1;

			// Offsets for third corner of simplex in ijk coords
			int i2, j2, k2;

			if (x0 >= y0)
			{
				if (y0 >= z0)
				{
					i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 1; k2 = 0; // X Y Z order
				}
				else if (x0 >= z0)
				{
					i1 = 1; j1 = 0; k1 = 0; i2 = 1; j2 = 0; k2 = 1; // X Z Y order
				}
				else
				{
					i1 = 0; j1 = 0; k1 = 1; i2 = 1; j2 = 0; k2 = 1; // Z X Y order
				}
			}
			else
			{
				if (y0 < z0)
				{
					i1 = 0; j1 = 0; k1 = 1; i2 = 0; j2 = 1; k2 = 1; // Z Y X order
				}
				else if (x0 < z0)
				{
					i1 = 0; j1 = 1; k1 = 0; i2 = 0; j2 = 1; k2 = 1; // Y Z X order
				}
				else
				{
					i1 = 0; j1 = 1; k1 = 0; i2 = 1; j2 = 1; k2 = 0; // Y X Z order
				}
			}

			// Offsets for second corner in xyz coords
			float x1 = x0 - i1 + G3;
			float y1 = y0 - j1 + G3;
			float z1 = z0 - k1 + G3;

			// Offsets for third corner in xyz coords
			float x2 = x0 - i2 + 2.0f * G3;
			float y2 = y0 - j2 + 2.0f * G3;
			float z2 = z0 - k2 + 2.0f * G3;

			// Offsets for fourth corner in xyz coords
			float x3 = x0 - 1.0f + 3.0f * G3;
			float y3 = y0 - 1.0f + 3.0f * G3;
			float z3 = z0 - 1.0f + 3.0f * G3;

			// Figure out hashed gradient indices of the corners
			int gi0 = util::hash(i, j, k);
			int gi1 = util::hash((i + i1), (j + j1), (k + k1));
			int gi2 = util::hash((i + i2), (j + j2), (k + k2));
			int gi3 = util::hash((i + 1), (j + 1), (k + 1));

			// Calculate contribution from corners
			// The falloff radius in 3D changes from 0.5f to 0.6f to avoid discontinuities.
			float n0 = contribution(gi0, x0, y0, z0);
			float n1 = contribution(gi1, x1, y1, z1);
			float n2 = contribution(gi2, x2, y2, z2);
			float n3 = contribution(gi3, x3, y3, z3);

			// Combine contributions to get final noise
			return 32.0f * (n0 + n1 + n2 + n3);
		}

		//////////////////////////
		/// Fractal variants ///////////////////////
		/// Adds octaves for more detailed noise ///
		/// Uses base simplex					 ///
		////////////////////////////////////////////

		/// 2D Fractal simplex noise, can output detailed cloud-like noise
		static float noiseFracCore(float x, float y, int octave, float persistence, float detail)
		{
			float res = 0;
			float frequency = 1;
			float amplitude = 1;
			float maxValue = 0;

			for (int i = 0; i < octave; i++)
			{
				res += noiseCore(x * frequency, y * frequency) * amplitude;

				maxValue += amplitude;

				amplitude *= persistence; // Decreases influence of finer details
				frequency *= detail; // Increase level of detail
			}

			// Normalize result
			return res / maxValue;
		}

		/// 3D Fractal simplex noise, can output detailed cloud-like noise
		static float noiseFracCore(float x, float y, float z, int octave, float persistence, float detail)
		{
			float res = 0;
			float frequency = 1;
			float amplitude = 1;
			float maxValue = 0;

			for (int i = 0; i < octave; i++)
			{
				res += noiseCore(x * frequency, y * frequency, z * frequency) * amplitude;

				maxValue += amplitude;

				amplitude *= persistence; // Decreases influence of finer details
				frequency *= detail; // Increase level of detail
			}

			// Normalize result
			return res / maxValue;
		}
	};

}