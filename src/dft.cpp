#include "dft.hpp"
#include <complex>
#include <numbers>

using namespace std::complex_literals;

std::vector<std::complex<double>>
dft(const std::vector<std::complex<double>> points) {
	size_t N = points.size();

	std::vector<std::complex<double>> coeffs;
	coeffs.reserve(N);

	const auto i = 1i;  // Define the imaginary unit
	const std::complex<double> PI = std::numbers::pi;

	for (int k = 0; k < N; ++k) {
		std::complex<double> x_k = 0;
		for (int n = 0; n < N; ++n) {
			std::complex<double> x_n = points[n];
			std::complex<double> exponent = -i * 2.0 * PI *
			                                (static_cast<double>(k) / N) *
			                                static_cast<double>(n);
			x_k += x_n * std::exp(exponent);
		}
		coeffs.push_back(static_cast<double>(1.0 / N) * x_k);
	};
	return coeffs;
}
