#include <raylib.h>

#include "hand/Finger.hpp"
#include "hand/SpatialFinger.hpp"

#include "rendering/FingerRenderer.hpp"
#include "rendering/SceneRenderer.hpp"


// Funciones específicas del ejemplo.
void DrawHUD(int selectedJoint);

void HandleInput(SpatialFinger<3>& finger, int& selectedJoint);


int main(){
    //Hacemos un suavezizado
    SetConfigFlags(FLAG_MSAA_4X_HINT);

    // Inicializamos la ventana.
    InitWindow(1600, 900, "Spatial Finger Demo");
    SetTargetFPS(60);

    // Configuramos la cámara.
    Camera3D camera = CreateCamera();

    // Establecemos los límites angulares de cada eslabón.
    AngularLimits f1(0, PI);
    AngularLimits f2(0, PI);
    AngularLimits f3(0, PI);

    // Declaramos un dedo de tres falanges.
    Finger<3> finger(
        {4, 2.2, 1.8},
        {0, 0, 0},
        {f1, f2, f3}
    );

    // Configuración espacial inicial.
    pose3d pose({0, 0, 0}, PI);

    // Restricciones de orientación espacial.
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


// Procesa las entradas del teclado y actualiza los ángulos
// mediante el método de Euler explícito.
void HandleInput(SpatialFinger<3>& finger, int& selectedJoint){

    // Tiempo transcurrido desde el frame anterior.
    const double dt = GetFrameTime();

    // Velocidades angulares en radianes por segundo.
    const double omega = PI;
    const double omegaZ = PI;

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
    //Tomamos captura de pantalla
    if (IsKeyPressed(KEY_P)) {
    TakeScreenshot("spatial_finger_demo.png");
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
    DrawText("P: Screenshot", 10, 190, 20, DARKGRAY);

}