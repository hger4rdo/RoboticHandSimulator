#include <hand.hpp>
#include <raylib.h>

#include "rendering/HandView.hpp"

int main(){

    // Construimos nuestra mano robotica
    Hand hand = CreateDefaultHand();

    // Suavizado de bordes
    SetConfigFlags(FLAG_MSAA_4X_HINT);

    // Inicializamos la ventana
    InitWindow(1600, 900, "Robotic Hand Simulator");
    SetTargetFPS(60);



    // Configuracion visual
    FingerStyle style{};

    // Ejecutamos el simulador
    HandView(hand, style);

    // Cerramos la aplicacion
    CloseWindow();

    return 0;
}