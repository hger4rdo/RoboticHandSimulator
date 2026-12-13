#pragma once

#include <raylib.h>
#include "hand/Hand.hpp"
#include "controllers/HandController.hpp"

// Renderizamos la interfaz de usuario
inline void DrawHandHUD(
    const Hand& hand,
    const HandControlState& state
){
    // Obtenemos el estado del dedo seleccionado
    double angle;
    double orientation;
    int numJoints;

    if(state.selectedFinger == "thumb"){
        numJoints = 2;

        angle = hand.GetThumb()
                    .GetAngles()[state.selectedJoint];

        orientation = hand.GetThumb().GetPose().theta;
    }
    else{
        numJoints = 3;

        const auto& finger =
            hand.GetFinger(state.selectedFinger);

        angle = finger.GetAngles()[state.selectedJoint];
        orientation = finger.GetPose().theta;
    }

    // Convertimos radianes a grados
    angle *= RAD2DEG;
    orientation *= RAD2DEG;


    // PANEL DE ESTADO

    DrawRectangle(20, 20, 360, 220, Fade(WHITE, 0.95f));
    DrawRectangleLines(20, 20, 360, 220, LIGHTGRAY);

    DrawText("ROBOTIC HAND SIMULATOR",
             35, 35, 20, DARKGRAY);

    DrawLine(35, 65, 365, 65, LIGHTGRAY);

    DrawText(
        TextFormat("Selected finger: %s",
                   state.selectedFinger.c_str()),
        35, 80, 20, DARKGRAY
    );

    DrawText(
        TextFormat("Selected joint: %d / %d",
                   state.selectedJoint + 1, numJoints),
        35, 110, 20, DARKGRAY
    );

    DrawText(
        TextFormat("Joint angle: %.1f deg", angle),
        35, 140, 20, DARKGRAY
    );

    DrawText(
        TextFormat("Orientation: %.1f deg", orientation),
        35, 170, 20, DARKGRAY
    );

    DrawFPS(35, 205);


    // PANEL DE CONTROLES

    const int x = GetScreenWidth() - 350;

    DrawRectangle(x, 20, 330, 335, Fade(WHITE, 0.95f));
    DrawRectangleLines(x, 20, 330, 335, LIGHTGRAY);

    DrawText("CONTROLS", x + 15, 35, 22, DARKGRAY);

    DrawLine(x + 15, 65, x + 315, 65, LIGHTGRAY);

    DrawText("1-5 : Select finger",
             x + 15, 80, 20, DARKGRAY);

    DrawText("Q / A : Joint 1 (+/-)",
             x + 15, 115, 20, DARKGRAY);

    DrawText("W / S : Joint 2 (+/-)",
             x + 15, 150, 20, DARKGRAY);

    DrawText("E / D : Joint 3 (+/-)",
             x + 15, 185, 20,
             numJoints == 2 ? LIGHTGRAY : DARKGRAY);

    DrawText("LEFT / RIGHT : Orientation",
             x + 15, 220, 20, DARKGRAY);

    DrawText("R : Reset hand",
             x + 15, 255, 20, DARKGRAY);

    DrawText("ESC : Exit",
             x + 15, 290, 20, DARKGRAY);
}