#pragma once
#include "hand/Finger.hpp"
#include <array>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include "geometry/Point2D.hpp"



//Validacion de los parametros del dedo
template<int n>
void Finger<n>::ValidateParameters() const{
    for(int i = 0; i < n; i++){

        //Validamos las longitudes
        if(L[i] <= 0){
            throw std::invalid_argument("Longitud de segmento invalida");
        }

        //Validamos los angulos iniciales
        if(Angles[i] < AllowedAngles[i].min_angle  ||
           Angles[i] > AllowedAngles[i].max_angle ){
            throw std::invalid_argument("Angulo inicial fuera de los limites");
        }
    }
}

// Constructor de la cadena cinematica.
template <int n>
Finger<n>::Finger(std::array<double, n> L,
                std::array<double, n> Angles,
                point2d Base) :
                L(L), Angles(Angles){
    //Consideramos los limites permitidos angulares
    for (int i = 0; i < n; i++) {
        AllowedAngles[i].min_angle  = 0.0;
        AllowedAngles[i].max_angle  = FINGER_PI/2.0;
    }
    //Validamos los parametros del dedo
    ValidateParameters();
    // Establecemos el punto de origen de la cadena cinematica.
    Pos[0] = Base;
    // Calculamos las posiciones iniciales del dedo.
    ForwardKinematics();
}

//Constructor con base por default
template <int n>
Finger<n>::Finger(std::array<double, n> L,
                std::array<double, n> Angles,
                std::array<AngularLimits, n> restrictions) :
                L(L), Angles(Angles), AllowedAngles(restrictions){

    //Validamos los parametros del dedo
    ValidateParameters();
                    // Establecemos el punto de origen de la cadena cinematica.
    Pos[0].x = 0;
    Pos[0].y = 0;
    // Calculamos las posiciones iniciales del dedo.
    ForwardKinematics();
}

//Constructor completamente personalizable
template <int n>
Finger<n>::Finger(std::array<double, n> L,
                std::array<double, n> Angles,
                std::array<AngularLimits, n> restrictions,
                point2d Base) :
                L(L), Angles(Angles), AllowedAngles(restrictions){

    //Validamos los parametros del dedo
    ValidateParameters();
                    // Establecemos el punto de origen de la cadena cinematica.
    Pos[0] = Base;
    // Calculamos las posiciones iniciales del dedo.
    ForwardKinematics();
}

//Constructor por defecto
template<int n>
Finger<n>::Finger(){
    //Colocamos longitudes y angulos por defecto
    for (int i = 0; i < n; i++) {
        L.at(i) = i+1;
        Angles.at(i) = 0;
        AllowedAngles[i].min_angle  = 0.0;
        AllowedAngles[i].max_angle  = FINGER_PI/2.0;
    }
    //Hacemos que la base del dedo este en el origen
    point2d Base(0,0);
    Pos[0] = Base;
    //Actualizamos las posiciones del dedo
    ForwardKinematics();
}


// Cinematica directa
template<int n>
void Finger<n>::ForwardKinematics(){

    //Inicializamos una variable para acumular los angulos
    double cum_angles = Angles[0]; // comienza con theta_0
    //iteramos sobre las posiciones
    for (int i = 1; i < n+1; i++) {
        Pos[i].x = Pos[i-1].x + L[i-1]*std::cos(cum_angles);
        Pos[i].y = Pos[i-1].y + L[i-1]*std::sin(cum_angles);

        //Evitamos acceder a elementos fuera de rango
        if(i < n)
            cum_angles += Angles[i];
    }
}


// Metodos Get
template<int n>
std::array<double, n> Finger<n>::GetAngles() const{
    return Angles;
}

template<int n>
std::array<double, n> Finger<n>::GetLengths() const{
    return L;
}

template<int n>
std::array<point2d, n + 1> Finger<n>::GetPos() const{
    return Pos;
}

//Metodos Set
template<int n>
void Finger<n>::SetAngle(int i, double angle){
    if(i >= n || i < 0){
        throw std::out_of_range("Indice de articulacion fuera de rango");
    }
    Angles[i] = std::clamp(angle,
                      AllowedAngles[i].min_angle ,
                      AllowedAngles[i].max_angle );

    ForwardKinematics();
}


