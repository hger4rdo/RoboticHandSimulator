#pragma once

#include <string>
#include "hand/Hand.hpp"
#include <raylib.h>

// Estructura para realizar el control de la mano
struct HandControlState{

    // Dedo actualmente seleccionado
    std::string selectedFinger = "index";

    // Articulacion actualmente seleccionada
    int selectedJoint = 0;

    // Velocidades angulares rad/s
    double angularSpeed = 2.0;
    double orientationSpeed = 1.0;
};


// Control de la mano mediante el teclado
inline void HandleHandInput(
    Hand& hand,
    HandControlState& state
){
    // Tiempo transcurrido entre fotogramas
    const double dt = GetFrameTime();

    // SELECCION DEL DEDO

    if(IsKeyPressed(KEY_ONE))
        state.selectedFinger = "thumb";

    if(IsKeyPressed(KEY_TWO))
        state.selectedFinger = "index";

    if(IsKeyPressed(KEY_THREE))
        state.selectedFinger = "middle";

    if(IsKeyPressed(KEY_FOUR))
        state.selectedFinger = "ring";

    if(IsKeyPressed(KEY_FIVE))
        state.selectedFinger = "pinky";


    // MOVIMIENTO ARTICULAR

    // Teclas para incrementar y disminuir los angulos
    const int increaseKeys[3] = {KEY_Q, KEY_W, KEY_E};
    const int decreaseKeys[3] = {KEY_A, KEY_S, KEY_D};

    // Determinamos el numero de articulaciones
    const bool isThumb = (state.selectedFinger == "thumb");
    const int numJoints = isThumb ? 2 : 3;

    // Validamos la articulacion seleccionada
    if(state.selectedJoint >= numJoints)
        state.selectedJoint = numJoints - 1;

    // Recorremos las articulaciones del dedo
    for(int i = 0; i < numJoints; i++){

        double deltaAngle = 0.0;

        if(IsKeyDown(increaseKeys[i]))
            deltaAngle += state.angularSpeed * dt;

        if(IsKeyDown(decreaseKeys[i]))
            deltaAngle -= state.angularSpeed * dt;

        // Si no hay movimiento, continuamos
        if(deltaAngle == 0.0)
            continue;

        // Seleccionamos la articulacion
        state.selectedJoint = i;

        // Obtenemos el angulo actual
        double currentAngle;

        if(isThumb){
            currentAngle = hand.GetThumb().GetAngles()[i];
        }
        else{
            currentAngle =
                hand.GetFinger(state.selectedFinger).GetAngles()[i];
        }

        // Actualizamos el angulo articular
        hand.SetAngle(
            state.selectedFinger,
            i,
            currentAngle + deltaAngle
        );
        }


    // MOVIMIENTO DE LA ORIENTACION

    double deltaOrientation = 0.0;

    if(IsKeyDown(KEY_LEFT))
        deltaOrientation += state.orientationSpeed * dt;

    if(IsKeyDown(KEY_RIGHT))
        deltaOrientation -= state.orientationSpeed * dt;

    // Actualizamos la orientacion del dedo
    if(deltaOrientation != 0.0){

        double currentOrientation;

        if(state.selectedFinger == "thumb"){
            currentOrientation = hand.GetThumb().GetPose().theta;
        }
        else{
            currentOrientation =
                hand.GetFinger(state.selectedFinger).GetPose().theta;
        }

        hand.SetOrientation(
            state.selectedFinger,
            currentOrientation + deltaOrientation
        );
    }


    // RESET DE LA MANO

    if(IsKeyPressed(KEY_R))
        hand.Reset();
}