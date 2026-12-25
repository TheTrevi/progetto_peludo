#ifndef MESH_H
#define MESH_H

#include "math/Vec3.h"
#include <vector>

struct Vertex {
    Vec3 position;
    Vec3 normal;
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<std::size_t> indices;   // tre per triangolo

    double zMin = 0.0;
    double zMax = 0.0;
};

#endif
