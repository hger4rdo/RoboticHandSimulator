#pragma once

#include <raylib.h>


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