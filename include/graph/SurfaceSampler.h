#ifndef SURFACE_SAMPLER_H
#define SURFACE_SAMPLER_H

#include "graph/Function.h"
#include "graph/Mesh.h"
#include <cstddef>

class SurfaceSampler {
public:
    SurfaceSampler() = default;

    SurfaceSampler(const Function& func,
                   double xMin, double xMax,
                   double yMin, double yMax,
                   std::size_t resolution);

    void updateValues(const Function& func,
                   double xMin, double xMax,
                   double yMin, double yMax,
                   std::size_t resolution);
    // Genera e restituisce la mesh di triangoli
    Mesh sample() const;


private:
    const Function* func_;
    double xMin_;
    double xMax_;
    double yMin_;
    double yMax_;
    std::size_t resolution_;
};

#endif
