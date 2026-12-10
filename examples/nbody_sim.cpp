#include <vector>
#include <cmath>

struct Vec3 {
    double x, y, z;
};

void calculate_forces(
    const std::vector<Vec3>& positions,
    const std::vector<double>& masses,
    double G,
    double softening,
    std::vector<Vec3> &forces
) {
    size_t N = positions.size();
    for (size_t i = 0; i < forces.size(); ++i)
        forces[i] = {0, 0, 0};

    for (size_t i = 0; i < N; ++i) {
        Vec3 force{0, 0, 0};

        for (size_t j = 0; j < N; ++j) {
            if (i == j)
                continue;

            double dx = positions[j].x - positions[i].x;
            double dy = positions[j].y - positions[i].y;
            double dz = positions[j].z - positions[i].z;

            double dist2 = dx*dx + dy*dy + dz*dz
                         + softening;

            double inv_dist = 1.0 / std::sqrt(dist2);
            double factor = G * masses[i] * masses[j]
                          * inv_dist * inv_dist * inv_dist;

            force.x += factor * dx;
            force.y += factor * dy;
            force.z += factor * dz;
        }

        forces[i] = force;
    }

    return forces;
}