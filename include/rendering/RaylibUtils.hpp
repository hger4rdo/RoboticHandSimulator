#pragma once

#include <raylib.h>

#include "geometry/Point3D.hpp"


// Convierte un punto 3D al tipo Vector3 de raylib.
inline Vector3 ToVector3(const point3d& p){

    return {
        static_cast<float>(p.x),
        static_cast<float>(p.y),
        static_cast<float>(p.z)
    };
}