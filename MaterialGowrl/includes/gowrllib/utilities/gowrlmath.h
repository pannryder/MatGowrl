#pragma once

namespace gowrllib
{
	namespace util
	{
		// Fast min
		inline float fastMin(float x, float y) 
		{
			return x < y ? x : y;
		}

		// Fast max
		inline float fastMax(float x, float y)
		{
			return x > y ? x : y;
		}

		// Fast abs
		inline float fastAbs(float f)
		{
			return f < 0 ? -f : f;
		}

		// Fast square root
		// famously from Quake 3
		inline float fastSqrt(float a) {
			const float TREHS = 1.5F;

			float x2 = a * 0.5f;
			float y = a;

			long int i = *(long*)&y;

			i = 0x5f3759df - (i >> 1);

			y = *(float*)&i;

			y = y * (TREHS - (x2 * y * y));
			y = y * (TREHS - (x2 * y * y));

			return a * y;
		}

		inline float fastPow(float base, float exp) {
			union { float f; uint32_t i; } u = { base };
			u.i = (uint32_t)(exp * (u.i - 0x3f7a3bea) + 0x3f7a3bea);
			return u.f;
		}

		// Smooth interpolation curve as defined by Ken Perlin
		// Flattens value to zero slope at t=0 and t=1 in order to prevent grid artifacts
		inline float fade(float t)
		{
			return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
		}

		// Linear interpolation, between a and b by factor t
		inline float lerp(float a, float b, float t)
		{
			return a + t * (b - a);
		}

		// Clamp x to (lo <-> hi)
		inline float clamp(float x, float lo, float hi)
		{
			return x < lo ? lo : (x > hi ? hi : x);
		}

		// Fast floor to int
		inline int fastFloor(float x)
		{
			return x > 0 ? static_cast<int>(x) : static_cast<int>(x) - 1;
		}

		// Fractional part of x (always positive)
		inline float fract(float x)
		{
			return x - static_cast<float>(fastFloor(x));
		}

		// 2D gradient
		inline float grad(int hash, float x, float y)
		{
			switch (hash & 3)
			{
			case 0: return x + y;
			case 1: return -x + y;
			case 2: return  x - y;
			case 3: return -x - y;
			default: return 0.0f;
			}
		}

		// 3D gradiant variant
		inline float grad(int hash, float x, float y, float z)
		{
			switch (hash & 15)
			{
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
			default: return 0.0f;
			}
		}

		// Seed generation
		// Converts a seed integer into a large coordinate offset
		// Uses large primes to avoid patterns at low seed values

		// 2D seed gen
		inline void seedOffset(int seed, float& offsetX, float& offsetY) {
			offsetX = (seed * 127.1f + 311.7f) * 0.1f;
			offsetY = (seed * 269.5f + 183.3f) * 0.1f;
		}

		// 3d seed gen
		inline void seedOffset(int seed, float& offsetX, float& offsetY, float& offsetZ) {
			offsetX = (seed * 127.1f + 311.7f) * 0.1f;
			offsetY = (seed * 269.5f + 183.3f) * 0.1f;
			offsetZ = (seed * 419.2f + 371.9f) * 0.1f;
		}
	}
}