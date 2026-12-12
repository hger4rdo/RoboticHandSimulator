#include <array>
#include <raylib.h>
#include <algorithm>
#include <cmath>

#include "hand/Finger.hpp"
#include "hand/SpatialFinger.hpp"


// Configuración visual de un dedo.
struct FingerStyle {

    // Radios relativos a la longitud mínima de las falanges.
    double jointRatio = 0.15;
    double segmentRatio = 0.07;

    // Reducción progresiva del grosor hacia la punta.
    double taper = 0;

    // Colores.
    Color jointColor = RED;
    Color segmentColor = BLACK;

    // Resolución de los cilindros.
    int sides = 24;
};


// Funciones auxiliares
Camera3D CreateCamera();

void DrawAxes(float length = 10.0f);

Vector3 ToVector3(const point3d& p);

double Distance3D(const point3d& a, const point3d& b);

void DrawHUD(int selectedJoint);

void HandleInput(SpatialFinger<3>& finger, int& selectedJoint);

template<int n>
void DrawFinger(
    const SpatialFinger<n>& finger,
    const FingerStyle& style = FingerStyle{}
);

void DrawGridXY(int slices = 20 , float spacing = 1.0f);


int main(){

    // Inicializamos la ventana.
    InitWindow(1600, 900, "Spatial Finger Demo");
    SetTargetFPS(60);

    // Configuramos la cámara.
    Camera3D camera = CreateCamera();

    //Establecemos los limites angulares
    // de cada eslabon
    AngularLimits f1(0, PI);
    AngularLimits f2(0, PI);
    AngularLimits f3(0, PI);


    // Declaramos un dedo de tres falanges.
    Finger<3> finger(
        {4, 2.2, 1.8},
        {0, 0, 0},
        {f1,f2,f3}
    );

    // Configuración espacial inicial.
    pose3d pose({0,0,0}, PI);

    AngularLimits orientation(-PI/6, PI/6);

    SpatialFinger<3> finger3d(finger, pose, orientation);

    // Configuración visual.
    FingerStyle style;

    // Articulación seleccionada.
    int selectedJoint = 0;

    // Ciclo principal.
    while(!WindowShouldClose()){

        HandleInput(finger3d, selectedJoint);

        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginMode3D(camera);
                DrawGridXY();
                DrawAxes();
                DrawFinger(finger3d, style);

            EndMode3D();

            DrawHUD(selectedJoint);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}


// Configura una cámara utilizando Z como eje vertical.
Camera3D CreateCamera(){

    Camera3D camera = {};

    camera.position = {8.0f, -12.0f, 9.0f};
    camera.target = {2.0f, 0.0f, 1.0f};
    camera.up = {0.0f, 0.0f, 1.0f};

    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    return camera;
}


// Dibuja los tres ejes del sistema de coordenadas.
void DrawAxes(float length){

    DrawLine3D({0, 0, 0}, {length, 0, 0}, RED);
    DrawLine3D({0, 0, 0}, {0, length, 0}, GREEN);
    DrawLine3D({0, 0, 0}, {0, 0, length}, BLUE);
}


// Calcula la distancia euclidiana entre dos puntos 3D.
double Distance3D(const point3d& a, const point3d& b){

    return std::hypot(
        b.x - a.x,
        b.y - a.y,
        b.z - a.z
    );
}


// Dibuja un dedo conservando sus proporciones geométricas.
template<int n>
void DrawFinger(
    const SpatialFinger<n>& finger,
    const FingerStyle& style
){

    static_assert(n > 0, "El dedo debe tener al menos una falange");

    // Obtenemos las posiciones tridimensionales.
    auto pos = finger.GetPositions3D();

    // Calculamos la longitud de la falange más pequeña.
    double minLength = Distance3D(pos[0], pos[1]);

    for(int i = 1; i < n; i++){

        double length = Distance3D(pos[i], pos[i + 1]);

        minLength = std::min(minLength, length);
    }

    // Radios iniciales proporcionales al tamaño del dedo.
    const double jointRadius = style.jointRatio * minLength;
    const double segmentRadius = style.segmentRatio * minLength;

    // Dibujamos las articulaciones y las falanges.
    for(int i = 0; i <= n; i++){

        // Posición relativa dentro de la cadena cinemática.
        double t = static_cast<double>(i) / n;

        // Factor de reducción del grosor.
        double factor = 1.0 - style.taper * t;

        // Radio de la articulación actual.
        float currentJointRadius =
            static_cast<float>(jointRadius * factor);

        // Dibujamos la articulación.
        DrawSphere(
            ToVector3(pos[i]),
            currentJointRadius,
            style.jointColor
        );

        // Dibujamos la falange si existe un punto siguiente.
        if(i < n){

            // Factor de reducción del siguiente extremo.
            double nextT = static_cast<double>(i + 1) / n;
            double nextFactor = 1.0 - style.taper * nextT;

            // Radios inicial y final de la falange.
            float startRadius =
                static_cast<float>(segmentRadius * factor);

            float endRadius =
                static_cast<float>(segmentRadius * nextFactor);

            DrawCylinderEx(
                ToVector3(pos[i]),
                ToVector3(pos[i + 1]),
                startRadius,
                endRadius,
                style.sides,
                style.segmentColor
            );
        }
    }
}


// Procesa las entradas del teclado y actualiza los ángulos
// mediante el método de Euler explícito.
void HandleInput(SpatialFinger<3>& finger, int& selectedJoint){

    // Tiempo transcurrido desde el frame anterior.
    const double dt = GetFrameTime();

    // Velocidades angulares en radianes por segundo.
    const double omega = PI ;
    const double omegaZ = PI ;

    // Seleccionamos la articulación.
    if(IsKeyPressed(KEY_ONE))   selectedJoint = 0;
    if(IsKeyPressed(KEY_TWO))   selectedJoint = 1;
    if(IsKeyPressed(KEY_THREE)) selectedJoint = 2;

    // Obtenemos el ángulo articular actual.
    auto angles = finger.GetAngles();

    double angle = angles[selectedJoint];

    // Flexión y extensión mediante Euler explícito.
    if(IsKeyDown(KEY_UP))
        angle += omega * dt;

    if(IsKeyDown(KEY_DOWN))
        angle -= omega * dt;

    // Actualizamos únicamente si el ángulo cambió.
    if(angle != angles[selectedJoint])
        finger.SetAngle(selectedJoint, angle);

    // Obtenemos la orientación espacial actual.
    double theta = finger.GetPose().theta;

    // Rotación del plano alrededor del eje Z.
    if(IsKeyDown(KEY_RIGHT))
        theta += omegaZ * dt;

    if(IsKeyDown(KEY_LEFT))
        theta -= omegaZ * dt;

    finger.SetOrientation(theta);

    // Restablecemos la configuración inicial.
    if(IsKeyPressed(KEY_R)){

        for(int i = 0; i < 3; i++)
            finger.SetAngle(i, 0.0);

        finger.SetOrientation(finger.GetInitAngle());

        selectedJoint = 0;
    }
}


// Dibuja la información de la simulación sobre la pantalla.
void DrawHUD(int selectedJoint){

    DrawFPS(10, 10);

    DrawText(
        TextFormat("Selected joint: %d", selectedJoint + 1),
        10, 40, 20, DARKGRAY
    );

    DrawText("1-3: Select joint", 10, 70, 20, DARKGRAY);
    DrawText("UP/DOWN: Flexion", 10, 100, 20, DARKGRAY);
    DrawText("RIGHT/LEFT: Rotate plane", 10, 130, 20, DARKGRAY);
    DrawText("R: Reset", 10, 160, 20, DARKGRAY);
}

// Dibuja una cuadrícula sobre el plano XY.
void DrawGridXY(int slices, float spacing){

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
// Convierte un punto 3D al tipo Vector3 de raylib.
Vector3 ToVector3(const point3d& p){

    return {
        static_cast<float>(p.x),
        static_cast<float>(p.y),
        static_cast<float>(p.z)
    };
}