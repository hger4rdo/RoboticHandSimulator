#pragma once

#include <optional>

#include "controllers/HandAnimationController.hpp"

namespace HandMotionPresets {

inline constexpr double kPi = 3.14159265358979323846;

// Convierte grados a radianes.
inline constexpr double ToRadians(double degrees)
{
    return degrees * kPi / 180.0;
}

// Abre los cinco dedos.
// Si se proporciona orientación, también gira el pulgar.
inline HandPose Open(
    std::optional<double> thumbOrientation = std::nullopt
)
{
    HandPose pose;

    pose.joints = {
        {"thumb",  {0.0, 0.0}},
        {"index",  {0.0, 0.0, 0.0}},
        {"middle", {0.0, 0.0, 0.0}},
        {"ring",   {0.0, 0.0, 0.0}},
        {"pinky",  {0.0, 0.0, 0.0}}
    };

    pose.thumbOrientation = thumbOrientation;

    return pose;
}

// Flexión del índice acompañada de movimiento del medio y anular.
// Pulgar y meñique conservan sus ángulos actuales.
inline HandPose IndexFlexion()
{
    HandPose pose;

    pose.joints = {
        {"index", {
            ToRadians(90),
            ToRadians(45),
            ToRadians(30)
        }},
        {"middle", {
            ToRadians(20),
            ToRadians(15),
            ToRadians(10)
        }},
        {"ring", {
            ToRadians(10),
            ToRadians(0),
            ToRadians(0)
        }},
        {"pinky", {
            ToRadians(0),
            ToRadians(0),
            ToRadians(0)
        }},
        {"thumb", {
            ToRadians(0),
            ToRadians(0),
        }}
    };

    return pose;
}

// Cierre palmar con orientación opcional del pulgar.
inline HandPose Palmar(
    std::optional<double> thumbOrientation = ToRadians(-90)
)
{
    HandPose pose;

    pose.joints = {
        {"thumb", {
            ToRadians(90),
            ToRadians(45)
        }},
        {"index", {
            ToRadians(90),
            ToRadians(45),
            ToRadians(30)
        }},
        {"middle", {
            ToRadians(90),
            ToRadians(45),
            ToRadians(30)
        }},
        {"ring", {
            ToRadians(90),
            ToRadians(45),
            ToRadians(30)
        }},
        {"pinky", {
            ToRadians(90),
            ToRadians(45),
            ToRadians(30)
        }}
    };

    pose.thumbOrientation = thumbOrientation;

    return pose;
}

// Aproximación a una pinza pulgar-índice.
// El meñique conserva sus ángulos actuales.
inline HandPose Pinch(
    std::optional<double> thumbOrientation = ToRadians(-160)
)
{
    HandPose pose;

    pose.joints = {
        {"index", {
            ToRadians(90),
            ToRadians(45),
            ToRadians(30)
        }},
        {"middle", {
            ToRadians(20),
            ToRadians(15),
            ToRadians(10)
        }},
        {"ring", {
            ToRadians(10),
            ToRadians(0),
            ToRadians(0)
        }},
        {"thumb", {
            ToRadians(90),
            ToRadians(45)
        }},
        {"pinky", {
            ToRadians(0),
            ToRadians(0),
            ToRadians(0)
        }}
    };

    pose.thumbOrientation = thumbOrientation;

    return pose;
}

} // namespace HandMotionPresets