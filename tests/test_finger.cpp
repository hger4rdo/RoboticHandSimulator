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

// Comprueba la inicializacion del constructor por defecto.
void TestDefaultConstructor(){
    Finger<3> finger;

    auto L = finger.GetLengths();
    auto Angles = finger.GetAngles();
    auto Pos = finger.GetPos();

    // Verificamos las longitudes y los angulos por defecto.
    for(int i = 0; i < 3; i++){
        assert(IsEqual(L[i], i+1));
        assert(IsEqual(Angles[i], 0));
    }

    // Verificamos las posiciones iniciales del dedo.
    CheckPoint(Pos[0], 0, 0);
    CheckPoint(Pos[1], 1, 0);
    CheckPoint(Pos[2], 3, 0);
    CheckPoint(Pos[3], 6, 0);

    std::cout << "[OK] TestDefaultConstructor\n";
}

// Comprueba la cinematica directa con angulos iniciales.
void TestInitialAngles(){
    Finger<3> finger({3,2,1}, {PI/2,PI/2,0}, {0,0});

    auto Pos = finger.GetPos();

    CheckPoint(Pos[0], 0, 0);
    CheckPoint(Pos[1], 0, 3);
    CheckPoint(Pos[2], -2, 3);
    CheckPoint(Pos[3], -3, 3);

    std::cout << "[OK] TestInitialAngles\n";
}

// Comprueba las restricciones articulares por defecto.
void TestDefaultLimits(){
    Finger<3> finger({3,2,1}, {0,0,0}, {0,0});

    // Intentamos superar el limite superior.
    finger.SetAngle(0, PI);

    assert(IsEqual(finger.GetAngles()[0], PI/2));
    CheckPoint(finger.GetPos()[3], 0, 6);

    // Intentamos superar el limite inferior.
    finger.SetAngle(0, -PI);

    assert(IsEqual(finger.GetAngles()[0], 0));
    CheckPoint(finger.GetPos()[3], 6, 0);

    // Asignamos un angulo dentro de los limites.
    finger.SetAngle(0, PI/4);

    assert(IsEqual(finger.GetAngles()[0], PI/4));

    CheckPoint(finger.GetPos()[3],
               6*std::cos(PI/4),
               6*std::sin(PI/4));

    std::cout << "[OK] TestDefaultLimits\n";
}

// Comprueba las restricciones personalizadas de cada articulacion.
void TestCustomLimits(){
    std::array<JointLimits, 3> restrictions = {{
        {-PI/4, PI/4},
        {0, PI/2},
        {0, PI/3}
    }};

    Finger<3> finger({3,2,1}, {0,0,0},
                     restrictions, {0,0});

    // Intentamos superar los limites superiores.
    finger.SetAngle(0, PI);
    finger.SetAngle(1, PI);
    finger.SetAngle(2, PI);

    auto Angles = finger.GetAngles();

    assert(IsEqual(Angles[0], PI/4));
    assert(IsEqual(Angles[1], PI/2));
    assert(IsEqual(Angles[2], PI/3));

    // Intentamos superar los limites inferiores.
    finger.SetAngle(0, -PI);
    finger.SetAngle(1, -PI);
    finger.SetAngle(2, -PI);

    Angles = finger.GetAngles();

    assert(IsEqual(Angles[0], -PI/4));
    assert(IsEqual(Angles[1], 0));
    assert(IsEqual(Angles[2], 0));

    // Verificamos las posiciones despues de la saturacion.
    CheckPoint(finger.GetPos()[3],
               6*std::cos(-PI/4),
               6*std::sin(-PI/4));

    std::cout << "[OK] TestCustomLimits\n";
}

// Comprueba el comportamiento de una articulacion fija.
void TestFixedJoint(){
    std::array<JointLimits, 1> restrictions = {{
        {PI/4, PI/4}
    }};

    Finger<1> finger({3}, {PI/4}, restrictions, {0,0});

    // Intentamos modificar el angulo en ambos sentidos.
    finger.SetAngle(0, PI);
    assert(IsEqual(finger.GetAngles()[0], PI/4));

    finger.SetAngle(0, -PI);
    assert(IsEqual(finger.GetAngles()[0], PI/4));

    // Verificamos que la posicion no haya cambiado.
    CheckPoint(finger.GetPos()[1],
               3*std::cos(PI/4),
               3*std::sin(PI/4));

    std::cout << "[OK] TestFixedJoint\n";
}

// Comprueba el manejo de longitudes invalidas.
void TestInvalidLengths(){
    bool exception = false;

    // Intentamos construir un dedo con una longitud negativa.
    try{
        Finger<3> finger({3,-2,1}, {0,0,0}, {0,0});
    }
    catch(const std::invalid_argument &e){
        exception = true;
    }

    assert(exception);

    exception = false;

    // Intentamos construir un dedo con una longitud igual a cero.
    try{
        Finger<3> finger({3,0,1}, {0,0,0}, {0,0});
    }
    catch(const std::invalid_argument &e){
        exception = true;
    }

    assert(exception);

    std::cout << "[OK] TestInvalidLengths\n";
}

// Comprueba el manejo de restricciones articulares invalidas.
void TestInvalidLimits(){
    std::array<JointLimits, 3> restrictions = {{
        {0, PI/2},
        {PI/2, 0},
        {0, PI/2}
    }};

    bool exception = false;

    // El limite inferior de la segunda articulacion
    // es mayor que su limite superior.
    try{
        Finger<3> finger({3,2,1}, {0,0,0},
                         restrictions, {0,0});
    }
    catch(const std::invalid_argument &e){
        exception = true;
    }

    assert(exception);

    std::cout << "[OK] TestInvalidLimits\n";
}

// Comprueba el manejo de angulos iniciales invalidos.
void TestInvalidInitialAngles(){
    bool exception = false;

    // Intentamos inicializar un angulo superior al permitido.
    try{
        Finger<3> finger({3,2,1}, {PI,0,0}, {0,0});
    }
    catch(const std::invalid_argument &e){
        exception = true;
    }

    assert(exception);

    exception = false;

    // Intentamos inicializar un angulo inferior al permitido.
    try{
        Finger<3> finger({3,2,1}, {0,-PI/4,0}, {0,0});
    }
    catch(const std::invalid_argument &e){
        exception = true;
    }

    assert(exception);

    exception = false;

    // Comprobamos tambien las restricciones personalizadas.
    std::array<JointLimits, 3> restrictions = {{
        {0, PI/4},
        {0, PI/2},
        {0, PI/3}
    }};

    try{
        Finger<3> finger({3,2,1}, {PI/2,0,0},
                         restrictions, {0,0});
    }
    catch(const std::invalid_argument &e){
        exception = true;
    }

    assert(exception);

    std::cout << "[OK] TestInvalidInitialAngles\n";
}


int main(){
    std::cout << "Ejecutando pruebas de Finger...\n\n";

    // Pruebas de cinematica directa.
    TestFinger3();
    TestFinger2();
    TestSetAngle();
    TestBase();
    TestGetters();
    TestExceptions();

    // Pruebas de los constructores.
    TestDefaultConstructor();
    TestInitialAngles();

    // Pruebas de las restricciones articulares.
    TestDefaultLimits();
    TestCustomLimits();
    TestFixedJoint();

    // Pruebas de validacion de parametros.
    TestInvalidLengths();
    TestInvalidLimits();
    TestInvalidInitialAngles();

    std::cout << "\nTodas las pruebas fueron exitosas.\n";

    return 0;
}