#pragma once
#include "utilities/gowrlmath.h"
#include "utilities/gowrlhash.h"

namespace gowrllib
{
	// Noise function returns
	enum class VoronoiOutput
	{
		F1, // distance to nearest point
		F2, // distance to second nearest
		F2MinusF1, // difference (cell border highlighting)
		Diagram,
	};

	enum class VoronoiCalc
	{
		Euclidean,
		Manhattan,
		Chebyshev,
		Minkowski
	};

	class Voronoi
	{
	public:

		// -- Base 2D with seeds --
		static float noise(float x, float y, float jitter, float minkExp, VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean, int seed = 0) {
			float sx, sy;
			util::seedOffset(seed, sx, sy);
			return noiseCore(x + sx, y + sy, jitter, minkExp, output, calc);
		}

		// -- Base 3D with seeds --
		static float noise(float x, float y, float z, float jitter, float minkExp, VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean, int seed = 0) {
			float sx, sy, sz;
			util::seedOffset(seed, sx, sy, sz);
			return noiseCore(x + sx, y + sy, z + sz, jitter, minkExp, output, calc);
		}

		// -- Fractal 2D with seeds --
		static float noiseFrac(float x, float y, float jitter, float minkExp,
			VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean,
			int octaves = 4, float persistence = 2.0f,
			float detail = 0.5f, int seed = 0)
		{
			float sx, sy;
			util::seedOffset(seed, sx, sy);
			return noiseFracCore(x + sx, y + sy, jitter, minkExp, output, calc, octaves, persistence, detail);
		}

		// -- Fractal 3D with seeds --
		static float noiseFrac(float x, float y, float z, float jitter, float minkExp,
			VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean,
			int octaves = 4, float persistence = 2.0f,
			float detail = 0.5f, int seed = 0)
		{
			float sx, sy, sz;
			util::seedOffset(seed, sx, sy, sz);
			return noiseFracCore(x + sx, y + sy, z + sz, jitter, minkExp, output, calc, octaves, persistence, detail);
		}

	private:

		////////////////////////
		/// 2D Voronoi Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////

		static float noiseCore(float x, float y, float jitter, float minkExp = 0.5f, VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean)
		{
			int xi = util::fastFloor(x);
			int yi = util::fastFloor(y);

			float f1 = 1e9f; // nearest distance, start at infinity
			float f2 = 1e9f; // second nearest

			int CX = 0;
			int CY = 0;

			// Search in 3x3 neighbourhood of cells
			for (int dy = -1; dy <= 1; dy++)
			{
				for (int dx = -1; dx <=1; dx++)
				{
					int cx = xi + dx;
					int cy = yi + dy;

					// "Random" seed generation
					float fx = cx + 0.5f + (util::fract(util::hash(cx, cy) * (1.0f / 255.0f)) - 0.5f) * jitter;
					float fy = cy + 0.5f + (util::fract(util::hash(cx + 127, cy) * (1.0f / 255.0f)) - 0.5f) * jitter;

					
					float distX = x - fx;
					float distY = y - fy;
					float dist = 0.0f;

					switch (calc){
					case VoronoiCalc::Manhattan:
						{
						// Distance from sample point to this seeded point (Manhattan)
						dist = util::fastAbs(distX) + util::fastAbs(distY);
						break;
						}
					case VoronoiCalc::Euclidean:
						{
						// Distance from sample point to this seeded point (Euclidean)
						dist = util::fastSqrt(distX * distX + distY * distY);
						break;
						}
					case VoronoiCalc::Chebyshev:
						{
						dist = util::fastMax(util::fastAbs(distX), util::fastAbs(distY));
						break;
						}
					case VoronoiCalc::Minkowski:
						dist = util::fastPow(util::fastPow(util::fastAbs(distX), minkExp) + util::fastPow(util::fastAbs(distY), minkExp),1.0f / minkExp);
						break;
					}

					// Update f1 and f2
					if (dist < f1)
					{
						f2 = f1; //old nearest becomes the second nearest
						f1 = dist;
						CX = cx;
						CY = cy;
					}
					else if (dist < f2)
					{
						f2 = dist;
					}

				}
			}

			return selectOutput(f1, f2, CX, CY, output);
		}


		////////////////////////
		/// 3D Voronoi Noise //////////////////////////////
		/// Returns a value roughly in range of -1 to 1 ///
		///////////////////////////////////////////////////
		static float noiseCore(float x, float y, float z, float jitter, float minkExp = 0.5f, VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean)
		{
			int xi = util::fastFloor(x);
			int yi = util::fastFloor(y);
			int zi = util::fastFloor(z);

			float f1 = 1e9f; // nearest distance, start at infinity
			float f2 = 1e9f; // second nearest
			
			int CX = 0;
			int CY = 0;
			int CZ = 0;

			// Search in 3x3 neighbourhood of cells
			for (int dz = -1; dz <= 1; dz++)
			{
				for (int dy = -1; dy <= 1; dy++)
				{
					for (int dx = -1; dx <= 1; dx++)
					{
						int cx = xi + dx;
						int cy = yi + dy;
						int cz = zi + dz;

						// "Random" seed generation
						float fx = cx + 0.5 + (util::fract(util::hash(cx, cy, cz) * (1.0f / 255.0f)) - 0.5f) * jitter;
						float fy = cy + 0.5 + (util::fract(util::hash(cx + 127, cy, cz) * (1.0f / 255)) - 0.5f) * jitter;
						float fz = cz + 0.5 + (util::fract(util::hash(cx, cy + 127, cz) * (1.0f / 255)) - 0.5f) * jitter;

						// Distance from sample point to this seeded point
						float distX = x - fx;
						float distY = y - fy;
						float distZ = z - fz;

						float dist = 0.0f;

						switch (calc)
						{
						case VoronoiCalc::Manhattan:
							{
								// Distance from sample point to this seeded point (Manhattan)
								dist = util::fastAbs(distX) + util::fastAbs(distY) + util::fastAbs(distZ);
								break;
							}
						case VoronoiCalc::Euclidean:
							{
							// Distance from sample point to this seeded point (Euclidean)
								dist = util::fastSqrt(distX * distX + distY * distY + distZ * distZ);
								break;
							}
						case VoronoiCalc::Chebyshev:
						{
							dist = util::fastMax(util::fastMax(util::fastAbs(distX), util::fastAbs(distZ)), util::fastMax(util::fastAbs(distY), util::fastAbs(distZ)));
							break;
						}
						case VoronoiCalc::Minkowski:
							dist = util::fastPow(
								util::fastPow(util::fastAbs(distX), minkExp) +
								util::fastPow(util::fastAbs(distY), minkExp) +
								util::fastPow(util::fastAbs(distZ), minkExp),
								1.0f / minkExp);
							break;
						}


						if (dist < f1) 
						{
							f2 = f1;
							f1 = dist;
							CX = cx;
							CY = cy;
							CZ = cz;
						}
						else if (dist < f2) 
						{
							f2 = dist;
						}

					}
				}
			}

			return selectOutput(f1, f2, CX, CY, CZ, output);
		}

		static float noiseFracCore(float x, float y, float jitter, float minkExp, VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean, int octave = 1, float persistence = 1.0f, float detail = 1.0f)
		{
			float res = 0;
			float frequency = 1;
			float amplitude = 1;
			float maxValue = 0;

			for (int i = 0; i < octave; i++)
			{
				res += noiseCore(x * frequency, y * frequency, jitter, minkExp, output, calc) * amplitude;

				maxValue += amplitude;

				amplitude *= persistence; // Decreases influence of finer details
				frequency *= detail; // Increase level of detail
			}

			// Normalize result
			return res / maxValue;
		}

		static float noiseFracCore(float x, float y, float z, float jitter, float minkExp, VoronoiOutput output = VoronoiOutput::F1, VoronoiCalc calc = VoronoiCalc::Euclidean, int octave = 1, float persistence = 1.0f, float detail = 1.0f)
		{
			float res = 0;
			float frequency = 1;
			float amplitude = 1;
			float maxValue = 0;

			for (int i = 0; i < octave; i++)
			{
				res += noiseCore(x * frequency, y * frequency, z * frequency, jitter, minkExp, output, calc) * amplitude;

				maxValue += amplitude;

				amplitude *= persistence; // Decreases influence of finer details
				frequency *= detail; // Increase level of detail
			}

			// Normalize result
			return res / maxValue;
		}

	
		////////////////////////
		/// Output selector /////////////////////////////////////////////
		/// F2-F1 is clamped to [0,1]; F1/F2 are scaled down since    ///
		/// the max possible distance across a cell is ~1.4 (sqrt(2)) ///
		/////////////////////////////////////////////////////////////////

		static float selectOutput(float f1, float f2, int CX, int CY, VoronoiOutput output) {
			switch (output) {
			case VoronoiOutput::F1:
				return util::clamp(f1, 0.0f, 1.0f);
			case VoronoiOutput::F2:
				return util::clamp(f2, 0.0f, 1.0f);
			case VoronoiOutput::F2MinusF1:
				return util::clamp(f2 - f1, 0.0f, 1.0f);
			case VoronoiOutput::Diagram:
				return util::fract(util::hash(CX, CY) * (1.0f / 225.0f));
			default:
				return 0.0f;
			}
		}

		// 3D Variant
		static float selectOutput(float f1, float f2, int CX, int CY, int CZ, VoronoiOutput output) {
			switch (output) {
			case VoronoiOutput::F1:
				return util::clamp(f1, 0.0f, 1.0f);
			case VoronoiOutput::F2:
				return util::clamp(f2, 0.0f, 1.0f);
			case VoronoiOutput::F2MinusF1:
				return util::clamp(f2 - f1, 0.0f, 1.0f);
			case VoronoiOutput::Diagram:
				return util::fract(util::hash(CX, CY, CZ) * (1.0f / 225.0f));
			default:
				return 0.0f;
			}
		}
	};
}