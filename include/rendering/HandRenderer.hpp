#pragma once

#include "hand/Hand.hpp"
#include "rendering/FingerStyle.hpp"
#include "rendering/FingerRenderer.hpp"


// Renderizamos la palma de la mano
inline void DrawPalm(){

    Vector3 center = {2.25f, 0.0f, 0.0f};

    constexpr float length = 4.5f;
    constexpr float width = 4.0f;
    constexpr float thickness = 0.5f;

    DrawCube(center, length, width, thickness, LIGHTGRAY);

    DrawCubeWires(center, length, width, thickness, DARKGRAY);
}

// Renderizamos todos los dedos de la mano
inline void DrawHand(
    const Hand& hand,
    const FingerStyle& style
){
    // Renderizamos la palma
    DrawPalm();

    // Renderizamos el pulgar
    DrawFinger(hand.GetThumb(), style);

    // Renderizamos los dedos de tres falanges
    for(const auto& [name, finger] : hand.GetFingers()){
        DrawFinger(finger, style);
    }
}


