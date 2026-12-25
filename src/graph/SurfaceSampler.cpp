#include "graph/SurfaceSampler.h"
#include "graph/Mesh.h"
#include "math/Vec2.h"
#include "math/Vec3.h"
#include <stdexcept>

SurfaceSampler::SurfaceSampler(const Function& func,
                               double xMin, double xMax,
                               double yMin, double yMax,
                               std::size_t resolution)
    : func_(&func),
      xMin_(xMin), xMax_(xMax),
      yMin_(yMin), yMax_(yMax),
      resolution_(resolution) {
    if (xMin_ >= xMax_) {
        throw std::invalid_argument("SurfaceSampler: xMin deve essere minore di xMax.");
    }
    if (yMin_ >= yMax_) {
        throw std::invalid_argument("SurfaceSampler: yMin deve essere minore di yMax.");
    }
    if (resolution_ == 0) {
        throw std::invalid_argument("SurfaceSampler: la risoluzione deve essere almeno 1.");
    }
}

void SurfaceSampler::updateValues(const Function& func,
                                  double xMin, double xMax,
                                  double yMin, double yMax,
                                  std::size_t resolution) {
    if (xMin >= xMax) {
        throw std::invalid_argument("SurfaceSampler: xMin deve essere minore di xMax.");
    }
    if (yMin >= yMax) {
        throw std::invalid_argument("SurfaceSampler: yMin deve essere minore di yMax.");
    }
    if (resolution == 0) {
        throw std::invalid_argument("SurfaceSampler: la risoluzione deve essere almeno 1.");
    }

    func_ = &func;
    xMin_ = xMin;
    xMax_ = xMax;
    yMin_ = yMin;
    yMax_ = yMax;
    resolution_ = resolution;
}

Mesh SurfaceSampler::sample() const {
    Mesh mesh;

    const std::size_t cols = resolution_ + 1;
    const std::size_t rows = resolution_ + 1;

    const double dx = (xMax_ - xMin_) / static_cast<double>(resolution_);
    const double dy = (yMax_ - yMin_) / static_cast<double>(resolution_);

    mesh.vertices.reserve(rows * cols);
    mesh.indices.reserve(resolution_ * resolution_ * 6);

    // Gen di tutti i vertici
    for (std::size_t j = 0; j < rows; ++j) {
        const double y = yMin_ + static_cast<double>(j) * dy;

        for (std::size_t i = 0; i < cols; ++i) {
            const double x = xMin_ + static_cast<double>(i) * dx;
            const double z = func_->evaluate(Vec2(x, y));

            if (z > mesh.zMax) mesh.zMax = z;
            if (z < mesh.zMin) mesh.zMin = z;

            Vertex v;
            v.position = Vec3(x, y, z);
            v.normal = Vec3(0.0, 0.0, 0.0);
            mesh.vertices.push_back(v);
        }
    }

    // Gen idx
    for (std::size_t j = 0; j < resolution_; ++j) {
        for (std::size_t i = 0; i < resolution_; ++i) {
            const std::size_t bl = j * cols + i;           // bottom-left
            const std::size_t br = bl + 1;                 // bottom-right
            const std::size_t tl = (j + 1) * cols + i;     // top-left
            const std::size_t tr = tl + 1;                 // top-right

            mesh.indices.push_back(bl);
            mesh.indices.push_back(br);
            mesh.indices.push_back(tr);

            mesh.indices.push_back(bl);
            mesh.indices.push_back(tr);
            mesh.indices.push_back(tl);
        }
    }

    return mesh;
}
