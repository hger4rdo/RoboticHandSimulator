#pragma once

#include <raylib.h>
#include "hand/Hand.hpp"
#include "rendering/FingerStyle.hpp"
#include "rendering/HandRenderer.hpp"
#include "rendering/SceneRenderer.hpp"
#include "rendering/HandHUD.hpp"
#include "controllers/HandController.hpp"

// Visualizacion interactiva de la mano robotica
inline void HandView(
    Hand& hand,
    const FingerStyle& style
){
    // Vista lateral
    const Camera3D sideCamera = CreateCamera(
        {2.0f, -10.0f, 12.0f},
        {3.0f, 0.0f, 1.0f}
    );

    // Vista frontal
    const Camera3D frontCamera = CreateCamera(
        {3.0f, 0.0f, 15.0f},
        {5.0f, 0.0f, 0.0f}
    );

    // Estado inicial de la vista
    bool frontView = true;

    // Estado del controlador
    HandControlState state;

    while(!WindowShouldClose()){

        // Procesamos el control de los dedos
        HandleHandInput(hand, state);

        // Geometria del boton
        Rectangle viewButton = {
            GetScreenWidth()/2.0f - 130.0f,
            GetScreenHeight() - 65.0f,
            260.0f,
            45.0f
        };

        // Detectamos si el cursor esta sobre el boton
        bool hovered = CheckCollisionPointRec(
            GetMousePosition(), viewButton
        );

        // Cambiamos de vista
        if(hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            frontView = !frontView;
        }

        // Seleccionamos la camara correspondiente
        const Camera3D& camera =
            frontView ? frontCamera : sideCamera;


        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginMode3D(camera);

                DrawGridXY();
                DrawAxes();
                DrawHand(hand, style);

            EndMode3D();

            // Renderizamos el HUD
            DrawHandHUD(hand, state);

            // Renderizamos el boton
            DrawRectangleRec(
                viewButton,
                hovered ? LIGHTGRAY : WHITE
            );

            DrawRectangleLinesEx(viewButton, 1.0f, GRAY);

            // Texto del boton
            const char* text = frontView
                ? "Switch to side view"
                : "Switch to front view";

            const int fontSize = 20;
            const int textWidth = MeasureText(text, fontSize);

            DrawText(
                text,
                viewButton.x + (viewButton.width - textWidth)/2,
                viewButton.y + (viewButton.height - fontSize)/2,
                fontSize,
                DARKGRAY
            );

        EndDrawing();
    }
}