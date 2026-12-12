#pragma once

#include <array>

#include "hand/Finger.hpp"
#include "geometry/Pose3D.hpp"
#include "geometry/Point3D.hpp"

template <int n>
class SpatialFinger {
private:
    Finger<n> finger;
    pose3d pose;

public:
    // Métodos
    //Constructor
    SpatialFinger(const Finger<n> &finger,
                const pose3d &pose);

    // Setters
    void SetAngle(int i, double angle);
    void SetOrientation(double theta);
    void SetOrigin(point3d position);
    void SetPose(const pose3d& pose);

    // Getters
    pose3d GetPose() const;
    std::array<point3d, n + 1> GetPositions3D() const;
    std::array<point2d, n + 1> GetPositions2D() const;


};

#include "SpatialFinger.tpp"