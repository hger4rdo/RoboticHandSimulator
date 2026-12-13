#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <hand.hpp>

constexpr double TOL = 1e-9;

// Compara dos numeros reales considerando una tolerancia
bool IsEqual(double a, double b){
    return std::abs(a - b) < TOL;
}


// Verificamos la construccion de la mano
void TestConstructor(){

    Hand hand = CreateDefaultHand();

    // Verificamos la cantidad de dedos
    assert(hand.GetFingers().size() == 4);

    // Verificamos los nombres de los dedos
    assert(hand.GetFingers().count("index") == 1);
    assert(hand.GetFingers().count("middle") == 1);
    assert(hand.GetFingers().count("ring") == 1);
    assert(hand.GetFingers().count("pinky") == 1);

    // Verificamos la cantidad de articulaciones
    assert(hand.GetThumb().GetAngles().size() == 2);

    for(const auto& [name, finger] : hand.GetFingers()){
        assert(finger.GetAngles().size() == 3);
    }
}


// Verificamos la modificacion de una articulacion
void TestSetAngle(){

    Hand hand = CreateDefaultHand();

    // Pulgar
    hand.SetAngle("thumb", 0, 0.3);

    assert(IsEqual(
        hand.GetThumb().GetAngles()[0], 0.3
    ));

    // Indice
    hand.SetAngle("index", 1, 0.5);

    assert(IsEqual(
        hand.GetFinger("index").GetAngles()[1], 0.5
    ));
}


// Verificamos la modificacion de todos los angulos
void TestSetAngles(){

    Hand hand = CreateDefaultHand();

    // Pulgar
    hand.SetAngles("thumb", {0.2, 0.4});

    auto thumbAngles = hand.GetThumb().GetAngles();

    assert(IsEqual(thumbAngles[0], 0.2));
    assert(IsEqual(thumbAngles[1], 0.4));

    // Dedos de tres falanges
    hand.SetAngles("index", {0.1, 0.3, 0.5});

    auto indexAngles = hand.GetFinger("index").GetAngles();

    assert(IsEqual(indexAngles[0], 0.1));
    assert(IsEqual(indexAngles[1], 0.3));
    assert(IsEqual(indexAngles[2], 0.5));
}


// Verificamos la orientacion espacial
void TestSetOrientation(){

    Hand hand = CreateDefaultHand();

    // Orientaciones dentro de los limites permitidos
    const double thumbTheta =
        hand.GetThumb().GetInitAngle() + 0.2;

    const double indexTheta =
        hand.GetFinger("index").GetInitAngle() + 0.3;

    hand.SetOrientation("thumb", thumbTheta);
    hand.SetOrientation("index", indexTheta);

    assert(IsEqual(
        hand.GetThumb().GetPose().theta, thumbTheta
    ));

    assert(IsEqual(
        hand.GetFinger("index").GetPose().theta, indexTheta
    ));
}


// Verificamos la independencia entre los dedos
void TestFingerIndependence(){

    Hand hand = CreateDefaultHand();

    // Modificamos exclusivamente el indice
    hand.SetAngles("index", {0.2, 0.4, 0.6});
    hand.SetOrientation("index", 0.3);

    // Verificamos el pulgar
    for(double angle : hand.GetThumb().GetAngles()){
        assert(IsEqual(angle, 0.0));
    }

    assert(IsEqual(
        hand.GetThumb().GetPose().theta,
        hand.GetThumb().GetInitAngle()
    ));

    // Verificamos los dedos restantes
    for(const auto& [name, finger] : hand.GetFingers()){

        if(name == "index")
            continue;

        for(double angle : finger.GetAngles()){
            assert(IsEqual(angle, 0.0));
        }

        assert(IsEqual(
            finger.GetPose().theta,
            finger.GetInitAngle()
        ));
    }
}


// Verificamos la independencia entre copias de una mano
// Verificamos la independencia entre copias de una mano
void TestHandCopy(){

    Hand hand1 = CreateDefaultHand();

    // Utilizamos el constructor de copia implicito
    Hand hand2 = hand1;

    // Modificamos la segunda mano
    hand2.SetAngle("index", 0, 0.5);
    hand2.SetAngle("thumb", 0, 0.3);
    hand2.SetOrientation("middle", 0.3);

    // Verificamos que la mano original no cambio
    assert(IsEqual(
        hand1.GetFinger("index").GetAngles()[0], 0.0
    ));

    assert(IsEqual(
        hand1.GetThumb().GetAngles()[0], 0.0
    ));

    assert(IsEqual(
        hand1.GetFinger("middle").GetPose().theta,
        hand1.GetFinger("middle").GetInitAngle()
    ));

    // Verificamos que la copia si cambio
    assert(IsEqual(
        hand2.GetFinger("index").GetAngles()[0], 0.5
    ));

    assert(IsEqual(
        hand2.GetThumb().GetAngles()[0], 0.3
    ));

    assert(IsEqual(
        hand2.GetFinger("middle").GetPose().theta, 0.3
    ));
}

// Verificamos el manejo de nombres invalidos
void TestInvalidFinger(){

    Hand hand = CreateDefaultHand();

    bool exceptionThrown = false;

    try{
        hand.SetAngle("invalid", 0, 0.5);
    }
    catch(const std::out_of_range&){
        exceptionThrown = true;
    }

    assert(exceptionThrown);
}


// Verificamos cantidades incorrectas de angulos
void TestInvalidAngles(){

    Hand hand = CreateDefaultHand();

    // El pulgar requiere exactamente dos angulos
    bool exceptionThrown = false;

    try{
        hand.SetAngles("thumb", {0.1, 0.2, 0.3});
    }
    catch(const std::invalid_argument&){
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    // El indice requiere exactamente tres angulos
    exceptionThrown = false;

    try{
        hand.SetAngles("index", {0.1, 0.2});
    }
    catch(const std::invalid_argument&){
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    // Verificamos que no se modificaron las articulaciones
    for(double angle : hand.GetThumb().GetAngles()){
        assert(IsEqual(angle, 0.0));
    }

    for(double angle : hand.GetFinger("index").GetAngles()){
        assert(IsEqual(angle, 0.0));
    }
}


// Verificamos la restauracion de la mano
void TestReset(){

    Hand hand = CreateDefaultHand();

    // Modificamos el pulgar
    hand.SetAngles("thumb", {0.3, 0.5});
    hand.SetOrientation("thumb", -0.5);

    // Modificamos los dedos restantes
    for(const auto& [name, finger] : hand.GetFingers()){

        hand.SetAngles(name, {0.2, 0.4, 0.6});
        hand.SetOrientation(name, 0.3);
    }

    // Restauramos la configuracion inicial
    hand.Reset();

    // Verificamos el pulgar
    for(double angle : hand.GetThumb().GetAngles()){
        assert(IsEqual(angle, 0.0));
    }

    assert(IsEqual(
        hand.GetThumb().GetPose().theta,
        hand.GetThumb().GetInitAngle()
    ));

    // Verificamos los dedos restantes
    for(const auto& [name, finger] : hand.GetFingers()){

        for(double angle : finger.GetAngles()){
            assert(IsEqual(angle, 0.0));
        }

        assert(IsEqual(
            finger.GetPose().theta,
            finger.GetInitAngle()
        ));
    }
}


int main(){

    TestConstructor();
    TestSetAngle();
    TestSetAngles();
    TestSetOrientation();
    TestFingerIndependence();
    TestHandCopy();
    TestInvalidFinger();
    TestInvalidAngles();
    TestReset();

    std::cout << "All Hand tests passed!\n";

    return 0;
}