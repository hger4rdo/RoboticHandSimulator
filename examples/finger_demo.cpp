#include <raylib.h>
#include "geometry/Point2D.hpp"
#include "hand/Finger.hpp"

void DrawGrid2d(int w, int h, int ox, int oy, int scale){
    //Dibujamos las lineas verticales
    for(int i = scale > 0 ? ox%scale : 0; i<w; i += scale)
    {
        DrawLine(i, 0, i, h, LIGHTGRAY);
    }

    //Dibujamos las lineas horizontales
    for(int i = oy%scale; i<h; i += scale)
    {
        DrawLine(0, i, w, i, LIGHTGRAY);
    }

    //Dibujamos los ejes cartesianos
    DrawLine(ox, 0, ox, h, DARKGRAY);
    DrawLine(0, oy, w, oy, DARKGRAY);
}

//Transformamos las coordenadas cartesianas a coordenadas de pantalla
Vector2 ToScreen(point2d p, double ox, double oy, double scale){
    Vector2 point;
    point.x = ox + scale*p.x;
    point.y = oy - scale*p.y;
    return point;
}

int main(){
    int width = 2000;
    int height = 1300;

    //Creamos una ventana
    InitWindow(width, height, "Finger Demo");
    //Seteamos el objetivo a 60fps
    SetTargetFPS(60);

    //Inicializamos nuestro dedo de 3 falanges
    Finger<3> f({4,2.2,1.8},{0,0,0},
                 {0,0});
    //Por defecto el dedo se encuentra sobre la horizontal
    //y su base se encuentra en el origen

    //Declaramos el origen
    double ox = width/2.0;
    double oy = height/2.0;

    //Factor de escala
    int scale = 100;

    //Radio de las articulaciones del dedo
    double radius = scale/5.0;

    //Velocidad angular de las articulaciones
    double omega = 2; //rad/s

    while(!WindowShouldClose()){
        float T = GetFrameTime(); //Tiempo entre fotogramas

        //EVENTOS:
        //Obtenemos los angulos actuales del dedo
        auto angles = f.GetAngles();

        //Incrementamos los angulos de las articulaciones
        if(IsKeyDown(KEY_Q)){
            f.SetAngle(0, angles[0] + omega*T);
        }
        if(IsKeyDown(KEY_W)){
            f.SetAngle(1, angles[1] + omega*T);
        }
        if(IsKeyDown(KEY_E)){
            f.SetAngle(2, angles[2] + omega*T);
        }

        //Disminuimos los angulos de las articulaciones
        if(IsKeyDown(KEY_A)){
            f.SetAngle(0, angles[0] - omega*T);
        }
        if(IsKeyDown(KEY_S)){
            f.SetAngle(1, angles[1] - omega*T);
        }
        if(IsKeyDown(KEY_D)){
            f.SetAngle(2, angles[2] - omega*T);
        }

        //DIBUJAMOS LOS CAMBIOS DEL DEDO DEBIDO A LA FK
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawGrid2d(width, height, ox, oy, scale);

        //Obtenemos las posiciones actualizadas del dedo
        auto positions = f.GetPos();

        //Dibujamos las falanges y las articulaciones
        for(int i = 0; i < positions.size(); i++){
            Vector2 current_point = ToScreen(positions[i], ox, oy, scale);

            //Conectamos el punto actual con el siguiente
            if(i < positions.size() - 1){
                Vector2 next_point = ToScreen(positions[i+1], ox, oy, scale);
                DrawLineEx(current_point, next_point, 20, BLACK);
            }

            //Dibujamos la articulacion
            DrawCircleV(current_point, radius, RED);
        }

        //Dibujamos los frames por segundo
        DrawFPS(20, 20);

        //Obtenemos los angulos despues de las actualizaciones
        angles = f.GetAngles();

        //Mostramos los angulos de las articulaciones en grados
        for(int i = 0; i < angles.size(); i++){
            DrawText(TextFormat("Theta %d: %.2f grados",
                     i, angles[i]*180.0/FINGER_PI),
                     20, 60 + 30*i, 25, DARKGRAY);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}