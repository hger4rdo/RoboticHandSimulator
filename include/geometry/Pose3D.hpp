#pragma once
#include "Point3D.hpp"

struct pose3d {
    point3d base; //Punto inicial 3D
    double theta = 0.0;

    pose3d(point3d base,double theta):
    base(base), theta(theta) {}
};