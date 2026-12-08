#include <vector>
#include <cstddef>

std::vector<float> saxpy(
    const std::vector<float>& x,
    const std::vector<float>& y,
    float alpha
) {
    size_t N = x.size();
    std::vector<float> result(N);

    for (size_t i = 0; i < N; ++i) {
        result[i] = alpha * x[i] + y[i];
    }

    return result;
}