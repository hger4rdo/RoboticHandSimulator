#pragma once

#include <cmath>

#include "geometry/Point3D.hpp"


// Calcula la distancia euclidiana entre dos puntos 3D.
inline double Distance3D(const point3d& a, const point3d& b){

    return std::hypot(
        b.x - a.x,
        b.y - a.y,
        b.z - a.z
    );
}