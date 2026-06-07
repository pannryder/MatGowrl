#pragma once

// Internal utilities needed for noise
#include "utilities/gowrlmath.h"
#include "utilities/gowrlhash.h"

// Noise algorithms
#include "perlin.h"
#include "simplex.h"
#include "voronoi.h"

// Ray marching
#include "sdf.h"
#include "raymarching.h"

// GLSL string constants and generators (GPU)
#include "glsl/shared_glsl.h"
#include "glsl/perlin_glsl.h"
#include "glsl/simplex_glsl.h"
#include "glsl/voronoi_glsl.h"
#include "glsl/sdf_glsl.h"
#include "glsl/raymarch_glsl.h"