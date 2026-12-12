#include <raylib.h>
#include "geometry/Point2D.hpp"
#include "hand/Finger.hpp"


// Funciones auxiliares.
void DrawGrid2d(int w, int h, int ox, int oy, int scale);

Vector2 ToScreen(point2d p, double ox, double oy, double scale);

void DrawHUD(const Finger<3>& finger);

void HandleInput(Finger<3>& finger, double omega);

void DrawFinger2D(const Finger<3>& finger,
                  double ox, double oy, int scale);


int main(){

    int width = 2000;
    int height = 1300;

    // Activamos el antialiasing.
    SetConfigFlags(FLAG_MSAA_4X_HINT);

    // Creamos la ventana.
    InitWindow(width, height, "Finger Demo");
    SetTargetFPS(60);

    // Inicializamos nuestro dedo de tres falanges.
    Finger<3> f(
        {4, 2.2, 1.8},
        {0, 0, 0},
        {0, 0}
    );

    // Origen del sistema de coordenadas.
    double ox = width / 2.0;
    double oy = height / 2.0;

    // Factor de escala.
    int scale = 100;

    // Velocidad angular en radianes por segundo.
    double omega = 2.0;

    // Ciclo principal.
    while(!WindowShouldClose()){

        // Procesamos las entradas del teclado.
        HandleInput(f, omega);

        // Dibujamos la escena.
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawGrid2d(width, height, ox, oy, scale);

            DrawFinger2D(f, ox, oy, scale);

            DrawHUD(f);

        EndDrawing();

        // Guardamos una captura de la escena.
        if(IsKeyPressed(KEY_P)){
            TakeScreenshot("finger_demo.png");
        }
    }

    CloseWindow();

    return 0;
}


// Dibuja una cuadrícula bidimensional.
void DrawGrid2d(int w, int h, int ox, int oy, int scale){

    if(scale <= 0)
        return;

    // Líneas verticales.
    for(int i = ox % scale; i < w; i += scale){

        DrawLine(i, 0, i, h, LIGHTGRAY);
    }

    // Líneas horizontales.
    for(int i = oy % scale; i < h; i += scale){

        DrawLine(0, i, w, i, LIGHTGRAY);
    }

    // Ejes cartesianos.
    DrawLine(ox, 0, ox, h, DARKGRAY);
    DrawLine(0, oy, w, oy, DARKGRAY);
}


// Transforma coordenadas cartesianas a coordenadas de pantalla.
Vector2 ToScreen(point2d p, double ox, double oy, double scale){

    return {
        static_cast<float>(ox + scale * p.x),
        static_cast<float>(oy - scale * p.y)
    };
}


// Procesa las entradas del teclado mediante Euler explícito.
void HandleInput(Finger<3>& finger, double omega){

    const double dt = GetFrameTime();

    auto angles = finger.GetAngles();

    // Incrementamos los ángulos.
    if(IsKeyDown(KEY_Q)){
        finger.SetAngle(0, angles[0] + omega * dt);
    }

    if(IsKeyDown(KEY_W)){
        finger.SetAngle(1, angles[1] + omega * dt);
    }

    if(IsKeyDown(KEY_E)){
        finger.SetAngle(2, angles[2] + omega * dt);
    }

    // Disminuimos los ángulos.
    if(IsKeyDown(KEY_A)){
        finger.SetAngle(0, angles[0] - omega * dt);
    }

    if(IsKeyDown(KEY_S)){
        finger.SetAngle(1, angles[1] - omega * dt);
    }

    if(IsKeyDown(KEY_D)){
        finger.SetAngle(2, angles[2] - omega * dt);
    }

    // Restablecemos la configuración inicial.
    if(IsKeyPressed(KEY_R)){

        for(int i = 0; i < 3; i++){
            finger.SetAngle(i, 0.0);
        }
    }
}


// Dibuja las falanges y articulaciones del dedo.
void DrawFinger2D(const Finger<3>& finger,
                  double ox, double oy, int scale){

    auto positions = finger.GetPos();

    // Dimensiones visuales.
    const float radius = scale / 5.0f;
    const float thickness = scale / 5.0f;

    // Dibujamos las falanges.
    for(int i = 0; i < 3; i++){

        Vector2 current = ToScreen(
            positions[i], ox, oy, scale
        );

        Vector2 next = ToScreen(
            positions[i + 1], ox, oy, scale
        );

        DrawLineEx(current, next, thickness, BLACK);
    }

    // Dibujamos las articulaciones y la punta.
    for(const auto& p : positions){

        DrawCircleV(
            ToScreen(p, ox, oy, scale),
            radius,
            RED
        );
    }
}


// Dibuja la información y los controles de la simulación.
void DrawHUD(const Finger<3>& finger){

    const int fontSize = 25;
    const int spacing = 35;
    const int x = 25;

    // Panel de fondo para mejorar la legibilidad.
    DrawRectangle(
        10, 10, 440, 455,
        Fade(RAYWHITE, 0.95f)
    );

    // Título.
    DrawText(
        "PLANAR FINGER SIMULATOR",
        x, 25, 28, DARKGRAY
    );

    DrawFPS(x, 65);

    // Ángulos articulares actuales.
    auto angles = finger.GetAngles();

    DrawText("JOINT ANGLES", x, 110, fontSize, BLACK);

    for(int i = 0; i < 3; i++){

        DrawText(
            TextFormat(
                "Theta %d: %.2f deg",
                i + 1,
                angles[i] * 180.0 / FINGER_PI
            ),
            x, 150 + spacing * i,
            fontSize, DARKGRAY
        );
    }

    // Instrucciones de movimiento.
    DrawText("CONTROLS", x, 270, fontSize, BLACK);

    DrawText("Q / A : Joint 1", x, 310, fontSize, DARKGRAY);
    DrawText("W / S : Joint 2", x, 340, fontSize, DARKGRAY);
    DrawText("E / D : Joint 3", x, 370, fontSize, DARKGRAY);
    DrawText("R : Reset", x, 400, fontSize, DARKGRAY);
    DrawText("P : Screenshot", x, 430, fontSize, DARKGRAY);
}