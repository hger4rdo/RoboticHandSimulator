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
    SetTargetFPS(90);



    // Configuracion visual
    FingerStyle style{};

    //Creamos un controlador de la animacion
    HandAnimationController animation;

    // Ejecutamos el simulador
    HandView(hand, style, animation);

    // Cerramos la aplicacion
    CloseWindow();

    return 0;
}