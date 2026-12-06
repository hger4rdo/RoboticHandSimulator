#include <raylib.h>

int main(){
    InitWindow(1000, 700, "Robotic Hand Simulator");

    SetTargetFPS(60);

    Camera3D camera = {};
    camera.position = {6.0f, 6.0f, 6.0f};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        DrawGrid(20, 1.0f);
        DrawCube({0, 1, 0}, 2, 2, 2, BLUE);
        DrawCubeWires({0, 1, 0}, 2, 2, 2, DARKBLUE);

        EndMode3D();

        DrawText("Robotic Hand Simulator", 20, 20, 25, BLACK);
        DrawFPS(20, 55);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
