#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include "hand/Finger.hpp"

constexpr double PI = 3.14159265358979323846;
constexpr double TOL = 1e-9;

// Compara dos numeros reales considerando una tolerancia.
bool IsEqual(double a, double b){
    return std::abs(a-b) < TOL;
}

// Comprueba las coordenadas de un punto.
void CheckPoint(point2d p, double x, double y){
    assert(IsEqual(p.x, x));
    assert(IsEqual(p.y, y));
}

// Prueba de un dedo de tres segmentos completamente extendido.
void TestFinger3(){
    Finger<3> finger({3,2,1}, {0,0,0}, {0,0});

    auto Pos = finger.GetPos();

    CheckPoint(Pos[0], 0, 0);
    CheckPoint(Pos[1], 3, 0);
    CheckPoint(Pos[2], 5, 0);
    CheckPoint(Pos[3], 6, 0);

    std::cout << "[OK] TestFinger3\n";
}

// Prueba de un dedo de dos segmentos.
void TestFinger2(){
    Finger<2> finger({3,2}, {0,0}, {0,0});

    auto Pos = finger.GetPos();

    CheckPoint(Pos[0], 0, 0);
    CheckPoint(Pos[1], 3, 0);
    CheckPoint(Pos[2], 5, 0);

    std::cout << "[OK] TestFinger2\n";
}

// Comprueba la actualizacion de las posiciones.
void TestSetAngle(){
    Finger<3> finger({3,2,1}, {0,0,0}, {0,0});

    finger.SetAngle(1, PI/2);

    auto Pos = finger.GetPos();

    CheckPoint(Pos[0], 0, 0);
    CheckPoint(Pos[1], 3, 0);
    CheckPoint(Pos[2], 3, 2);
    CheckPoint(Pos[3], 3, 3);

    // Modificamos una segunda articulacion.
    finger.SetAngle(2, PI/2);

    Pos = finger.GetPos();

    CheckPoint(Pos[3], 2, 2);

    std::cout << "[OK] TestSetAngle\n";
}

// Comprueba que la base no tenga que estar en el origen.
void TestBase(){
    Finger<3> finger({3,2,1}, {0,0,0}, {2,3});

    auto Pos = finger.GetPos();

    CheckPoint(Pos[0], 2, 3);
    CheckPoint(Pos[1], 5, 3);
    CheckPoint(Pos[2], 7, 3);
    CheckPoint(Pos[3], 8, 3);

    std::cout << "[OK] TestBase\n";
}

// Comprueba que los getters retornen los valores correctos.
void TestGetters(){
    Finger<3> finger({3,2,1}, {0,0,0}, {0,0});

    auto L = finger.GetLengths();

    assert(IsEqual(L[0], 3));
    assert(IsEqual(L[1], 2));
    assert(IsEqual(L[2], 1));

    finger.SetAngle(1, PI/2);

    auto Angles = finger.GetAngles();

    assert(IsEqual(Angles[0], 0));
    assert(IsEqual(Angles[1], PI/2));
    assert(IsEqual(Angles[2], 0));

    std::cout << "[OK] TestGetters\n";
}

// Comprueba el manejo de indices invalidos.
void TestExceptions(){
    Finger<3> finger({3,2,1}, {0,0,0}, {0,0});

    bool exception = false;

    try{
        finger.SetAngle(-1, PI);
    }
    catch(const std::out_of_range &e){
        exception = true;
    }

    assert(exception);

    exception = false;

    try{
        finger.SetAngle(3, PI);
    }
    catch(const std::out_of_range &e){
        exception = true;
    }

    assert(exception);

    // Verificamos que las operaciones invalidas
    // no hayan modificado el estado del dedo.
    CheckPoint(finger.GetPos()[3], 6, 0);

    std::cout << "[OK] TestExceptions\n";
}

int main(){
    std::cout << "Ejecutando pruebas de Finger...\n\n";

    TestFinger3();
    TestFinger2();
    TestSetAngle();
    TestBase();
    TestGetters();
    TestExceptions();

    std::cout << "\nTodas las pruebas fueron exitosas.\n";

    return 0;
}