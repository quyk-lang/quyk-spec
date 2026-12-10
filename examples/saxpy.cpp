#include <vector>
#include <cstddef>

void saxpy(
    const std::vector<float>& x,
    const std::vector<float>& y,
    float alpha,
    std::vector<float> &result
) {
    size_t N = x.size();

    for (size_t i = 0; i < N; ++i) {
        result[i] = alpha * x[i] + y[i];
    }
}