#pragma once

#include <raylib.h>


// Configura una camara utilizando Z como eje vertical
inline Camera3D CreateCamera(
    Vector3 position = {8.0f, -12.0f, 9.0f},
    Vector3 target = {2.0f, 0.0f, 1.0f},
    float fovy = 45.0f
){
    Camera3D camera{};

    camera.position = position;
    camera.target = target;
    camera.up = {0.0f, 0.0f, 1.0f};

    camera.fovy = fovy;
    camera.projection = CAMERA_PERSPECTIVE;

    return camera;
}

// Dibuja los tres ejes del sistema de coordenadas.
inline void DrawAxes(float length = 10.0f){

    DrawLine3D({0, 0, 0}, {length, 0, 0}, RED);
    DrawLine3D({0, 0, 0}, {0, length, 0}, GREEN);
    DrawLine3D({0, 0, 0}, {0, 0, length}, BLUE);
}


// Dibuja una cuadrícula sobre el plano XY.
inline void DrawGridXY(int slices = 20, float spacing = 1.0f){

    float halfSize = slices * spacing / 2.0f;

    for(int i = 0; i <= slices; i++){

        float p = -halfSize + i * spacing;

        // Líneas paralelas al eje X.
        DrawLine3D(
            {-halfSize, p, 0},
            { halfSize, p, 0},
            LIGHTGRAY
        );

        // Líneas paralelas al eje Y.
        DrawLine3D(
            {p, -halfSize, 0},
            {p,  halfSize, 0},
            LIGHTGRAY
        );
    }
}