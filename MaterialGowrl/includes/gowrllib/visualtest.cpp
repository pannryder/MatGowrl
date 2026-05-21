#include <fstream>
#include <iostream>
#include <chrono>
#include "gowrllib.h"

/// 
/// The point of this test is to confirm a noise texture is being generated with the implemented math,
/// to test such, I shall be exporting the test as a .ppm file
/// 


// 2D Noise (Perlin and Simplex)
int maina()
{
	auto start = std::chrono::high_resolution_clock::now();
	//output size
	const int width = 256;
	const int height = 256;

	// output noise scale
	const float scale = 0.01f;

	// output file
	std::ofstream file("testImages/simplex_2D.ppm");

	// PPM header
	file << "P3\n" << width << " " << height << "\n255\n";

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			// noiseNorm returns [0, 1], multiply to [0, 255]
            //int v = static_cast<int>(gowrllib::Perlin ::noiseFracNorm(x * scale, y * scale, 4, 0.5f, 2.0f) * 255);
            int v = static_cast<int>(gowrllib::Simplex::noiseNorm(x * scale, y * scale) * 255);
			file << v << " " << v << " " << v << " ";
		}
		file << "\n";
	}

	file.close();

	auto end = std::chrono::high_resolution_clock::now();
	std::chrono::duration<double, std::milli> duration = end - start;
	std::cout << "Execution time: " << duration.count() << " ms" << std::endl;

	return 0;
}

// Voronoi noise
int main() {
    auto start = std::chrono::high_resolution_clock::now();
    const int width = 256;
    const int height = 256;
    const float scale = 0.05f;

    std::ofstream f1_file("testImages/voronoi_f1_euc_fractest.ppm");
    std::ofstream f2_file("testImages/voronoi_f2_euc_fractest.ppm");
    std::ofstream border_file("testImages/voronoi_border_euc_fractest.ppm");
    std::ofstream diagram_file("testImages/voronoi_diagram_euc_fractest.ppm");

    f1_file << "P3\n" << width << " " << height << "\n255\n";
    f2_file << "P3\n" << width << " " << height << "\n255\n";
    border_file << "P3\n" << width << " " << height << "\n255\n";
    diagram_file << "P3\n" << width << " " << height << "\n255\n";

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float fx = x * scale;
            float fy = y * scale;

            gowrllib::VoronoiCalc calc = gowrllib::VoronoiCalc::Euclidean;

            int f1 = static_cast<int>(gowrllib::Voronoi::noiseFrac(fx, fy, gowrllib::VoronoiOutput::F1, calc, 4, 0.5f, 2.0f) * 255);
            int f2 = static_cast<int>(gowrllib::Voronoi::noiseFrac(fx, fy, gowrllib::VoronoiOutput::F2, calc, 4, 0.5f, 2.0f) * 255);
            int b = static_cast<int>(gowrllib::Voronoi::noiseFrac(fx, fy, gowrllib::VoronoiOutput::F2MinusF1, calc, 4, 0.5f, 2.0f) * 255);
            int d = static_cast<int>(gowrllib::Voronoi::noiseFrac(fx, fy, gowrllib::VoronoiOutput::Diagram, calc, 4, 0.5f, 2.0f) * 255);

            f1_file << f1 << " " << f1 << " " << f1 << " ";
            f2_file << f2 << " " << f2 << " " << f2 << " ";
            border_file << b << " " << b << " " << b << " ";
            diagram_file << d << " " << d << " " << d << " ";
        }
        f1_file << "\n";
        f2_file << "\n";
        border_file << "\n";
        diagram_file << "\n";
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;
    std::cout << "Execution time: " << duration.count() << " ms" << std::endl;

    return 0;
}
