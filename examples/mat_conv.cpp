#include <vector>
#include <cstddef>

std::vector<float> convolution_2d(
    const std::vector<float>& image,
    const std::vector<float>& kernel,
    size_t width,
    size_t height,
    size_t kernel_size
) {
    std::vector<float> output(width * height, 0.0f);

    int radius = static_cast<int>(kernel_size / 2);

    for (size_t y = radius; y < height - radius; ++y) {
        for (size_t x = radius; x < width - radius; ++x) {
            float sum = 0.0f;

            for (size_t ky = 0; ky < kernel_size; ++ky) {
                for (size_t kx = 0; kx < kernel_size; ++kx) {
                    size_t iy = y + ky - radius;
                    size_t ix = x + kx - radius;

                    sum += image[iy * width + ix]
                         * kernel[ky * kernel_size + kx];
                }
            }

            output[y * width + x] = sum;
        }
    }

    return output;
}