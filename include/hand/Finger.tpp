#pragma once
#include "Finger.hpp"
#include <array>
#include <cmath>
#include <stdexcept>

// Constructor de la cadena cinematica.
template <int n>
Finger<n>::Finger(std::array<double, n> L,
                  std::array<double, n> Angles,
                  point2d Base) :
                  L(L), Angles(Angles){

    // Establecemos el punto de origen de la cadena cinematica.
    Pos[0] = Base;
    // Calculamos las posiciones iniciales del dedo.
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
    Angles[i] = angle;
    ForwardKinematics();
}


