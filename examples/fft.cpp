#include <vector>
#include <complex>
#include <cmath>
#include <algorithm>

using Complex = std::complex<double>;

std::vector<Complex> fft(std::vector<Complex> data) {
    size_t N = data.size();

    // Bit-reversal permutation
    size_t j = 0;

    for (size_t i = 1; i < N; ++i) {
        size_t bit = N >> 1;

        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }

        j ^= bit;

        if (i < j)
            std::swap(data[i], data[j]);
    }

    // Butterfly stages
    for (size_t len = 2; len <= N; len <<= 1) {
        double angle = -2.0 * M_PI / len;
        Complex wlen(std::cos(angle), std::sin(angle));

        for (size_t i = 0; i < N; i += len) {
            Complex w(1.0, 0.0);

            for (size_t k = 0; k < len / 2; ++k) {
                Complex u = data[i + k];
                Complex v = data[i + k + len / 2] * w;

                data[i + k] = u + v;
                data[i + k + len / 2] = u - v;

                w *= wlen;
            }
        }
    }

    return data;
}