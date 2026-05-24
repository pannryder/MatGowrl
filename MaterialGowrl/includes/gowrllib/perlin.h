#pragma once
#include "utilities/gowrlmath.h"
#include "utilities/gowrlhash.h"

namespace gowrllib
{
	class Perlin
	{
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

		///////////////////////
		/// 2D Perlin Noise ///////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		
		static float noiseCore(float x, float y)
		{


			// Get integer grid cell coords
			int xi = util::fastFloor(x);
			int yi = util::fastFloor(y);

			// Get position within cell [0, 1]
			float xf = x - static_cast<float>(xi);
			float yf = y - static_cast<float>(yi);

			// Compute fade curves for smooth interpolation
			float u = util::fade(xf);
			float v = util::fade(yf);

			// Hash 4 corner coords, wrapping them to permutation table range
			int aa = util::hash(xi, yi);
			int ab = util::hash(xi, yi + 1);
			int ba = util::hash(xi + 1, yi);
			int bb = util::hash(xi + 1, yi + 1);

			// compute gradient influence and interpolate
			float res = util::lerp(
				util::lerp(util::grad(aa, xf, yf), util::grad(ba, xf - 1.0f, yf), u),
				util::lerp(util::grad(ab, xf, yf - 1.0f), util::grad(bb, xf - 1.0f, yf - 1.0f), u),
				v);

			return res;

		}

		///////////////////////
		/// 3D Perlin Noise ///////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		
		static float noiseCore(float x, float y, float z)
		{
			// Get integer grid cell coords
			int xi = util::fastFloor(x);
			int yi = util::fastFloor(y);
			int zi = util::fastFloor(z);

			// Get position within cell [0, 1]
			float xf = x - static_cast<float>(xi);
			float yf = y - static_cast<float>(yi);
			float zf = z - static_cast<float>(zi);

			// Compute fade curves for smooth interpolation
			float u = util::fade(xf);
			float v = util::fade(yf);
			float w = util::fade(zf);

			// Hash 8 corner coords, wrapping them to permutation table range
			int aaa = util::hash(xi, yi, zi);
			int aab = util::hash(xi, yi, zi + 1);
			int aba = util::hash(xi, yi + 1, zi);
			int abb = util::hash(xi, yi + 1, zi + 1);
			int baa = util::hash(xi + 1, yi, zi);
			int bab = util::hash(xi + 1, yi, zi + 1);
			int bba = util::hash(xi + 1, yi + 1, zi);
			int bbb = util::hash(xi + 1, yi + 1, zi + 1);

			// compute gradient influence and interpolate
			float x1 = util::lerp(util::grad(aaa, xf, yf, zf),
				util::grad(baa, xf - 1.0f, yf, zf), u);
			float x2 = util::lerp(util::grad(aba, xf, yf - 1.0f, zf),
				util::grad(bba, xf - 1.0f, yf - 1.0f, zf), u);
			float y1 = util::lerp(x1, x2, v);

			x1 = util::lerp(util::grad(aab, xf, yf, zf - 1.0f),
				util::grad(bab, xf - 1.0f, yf, zf - 1.0f), u);
			x2 = util::lerp(util::grad(abb, xf, yf - 1.0f, zf - 1.0f),
				util::grad(bbb, xf - 1.0f, yf - 1.0f, zf - 1.0f), u);
			float y2 = util::lerp(x1, x2, v);

			return util::lerp(y1, y2, w);
		}

		//////////////////////////
		/// Fractal variants ///////////////////////
		/// Adds octaves for more detailed noise ///
		/// Uses base perlin					 ///
		////////////////////////////////////////////

		/// 2D Fractal perlin noise, can output detailed cloud-like noise
		static float noiseFracCore(float x, float y, int octave, float persistence, float detail)
		{
			float res = 0;
			float frequency = 1;
			float amplitude = 1;
			float maxValue = 0;

			for (int i = 0; i < octave; i++)
			{
				res += noise(x * frequency, y * frequency) * amplitude;

				maxValue += amplitude;

				amplitude *= persistence; // Decreases influence of finer details
				frequency *= detail; // Increase level of detail
			}

			// Normalize result
			return res / maxValue;
		}

		/// 3D Fractal perlin noise, can output detailed cloud-like noise
		static float noiseFracCore(float x, float y, float z, int octave, float persistence, float detail)
		{
			float res = 0;
			float frequency = 1;
			float amplitude = 1;
			float maxValue = 0;

			for (int i = 0; i < octave; i++)
			{
				res += noise(x * frequency, y * frequency, z * frequency) * amplitude;

				maxValue += amplitude;

				amplitude *= persistence; // Decreases influence of finer details
				frequency *= detail; // Increase level of detail
			}

			// Normalize result
			return res / maxValue;
		}
	};
}
