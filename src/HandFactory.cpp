#include "hand/HandFactory.hpp"
#include "geometry/AngularLimits.hpp"

// Declaramos una forma default para construir la mano
Hand CreateDefaultHand(){

    constexpr double PI = 3.14159265358979323846;

    // PULGAR
    Finger<2> thumb2d(
        {1.6, 1.1},
        {0, 0},
        {0, 0}
    );

    //Restricciones angulaes
    AngularLimits thumb_z_orientation;
    thumb_z_orientation.min_angle = -(5*PI)/9;
    thumb_z_orientation.max_angle = PI/6;

    SpatialFinger<2> thumb(
        thumb2d,
        pose3d{{1.5, -1.8, 0},
            -PI/3,
            },
            thumb_z_orientation

    );


    // INDICE
    Finger<3> index2d(
        {2.0, 1.2, 0.9},
        {0, 0, 0},
        {0, 0}
    );

    SpatialFinger<3> index(
        index2d,
        pose3d{{4.5, -1.5, 0}, 0}
    );


    // DEDO MEDIO
    Finger<3> middle2d(
        {2.3, 1.4, 1.0},
        {0, 0, 0},
        {0, 0}
    );

    SpatialFinger<3> middle(
        middle2d,
        pose3d{{4.5, -0.5, 0}, 0}
    );


    // ANULAR
    Finger<3> ring2d(
        {2.1, 1.3, 0.9},
        {0, 0, 0},
        {0, 0}
    );

    SpatialFinger<3> ring(
        ring2d,
        pose3d{{4.5, 0.5, 0}, 0}
    );


    // MENIQUE
    Finger<3> pinky2d(
        {1.5, 1.0, 0.7},
        {0, 0, 0},
        {0, 0}
    );

    SpatialFinger<3> pinky(
        pinky2d,
        pose3d{{4.5, 1.5, 0}, 0}
    );


    // Construimos y retornamos la mano completa
    return Hand(thumb, index, middle, ring, pinky);
}