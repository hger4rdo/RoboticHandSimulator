#pragma once

#include "SpatialFinger.hpp"
#include "geometry/Point3D.hpp"
#include "hand/Finger.hpp"
#include <array>
#include <cmath>

// Constructor
template<int n>
SpatialFinger<n>::SpatialFinger(
    const Finger<n>& finger,
    const pose3d& pose,
    const AngularLimits &orientationLimits):
    finger(finger),
    pose(pose),
    orientationLimits(orientationLimits) {
        //Angulo inicial con el que comienza el dedo
        theta0 = pose.theta;
    }

//Constructor con limites angulares por defecto
// Constructor con limites angulares por defecto.
template<int n>
SpatialFinger<n>::SpatialFinger(
    const Finger<n>& finger,
    const pose3d& pose
):
    finger(finger),
    pose(pose),
    orientationLimits(-2 * FINGER_PI, 2 * FINGER_PI),
    theta0(pose.theta)
{}


// Setters
template<int n>
void SpatialFinger<n>::SetAngle(int i, double angle){
    finger.SetAngle(i, angle);
    }

template<int n>
void SpatialFinger<n>::SetOrientation(double theta){

    pose.theta = std::clamp(
        theta,
        theta0 + orientationLimits.min_angle ,
        theta0 + orientationLimits.max_angle
    );
}

template<int n>
void SpatialFinger<n>::SetOrigin(point3d position){
    pose.base = position;
}

template<int n>
void SpatialFinger<n>::SetPose(const pose3d& pose){

    SetOrigin(pose.base);
    SetOrientation(pose.theta);
}

// Getters
template<int n>
pose3d SpatialFinger<n>::GetPose() const {
    return pose;
}

template<int n>
std::array<point3d, n + 1> SpatialFinger<n>::GetPositions3D() const {
    std::array<point3d, n + 1> positions;

    // Obtenemos las posiciones del dedo planar
    auto pos2d = finger.GetPos();

    // Calculamos el seno y coseno de la orientación
    double c = std::cos(pose.theta);
    double s = std::sin(pose.theta);

    // Anclamos la base del dedo
    positions[0] = pose.base;

    // Transformamos las posiciones al espacio 3D
    for(int i = 1; i < n + 1; i++){

        double x = pos2d[i].x - pos2d[0].x;
        double y = pos2d[i].y - pos2d[0].y;

        positions[i].x = pose.base.x + x * c;
        positions[i].y = pose.base.y + x * s;
        positions[i].z = pose.base.z + y;
    }

    return positions;
}

template<int n>
std::array<point2d, n + 1> SpatialFinger<n>::GetPositions2D() const {
    return finger.GetPos();
}

template<int n>
std::array<double, n> SpatialFinger<n>::GetAngles() const {
    return finger.GetAngles();
}
template<int n>
double SpatialFinger<n>::GetInitAngle() const{
    return theta0;
}




