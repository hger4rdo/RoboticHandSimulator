#pragma once

// Estructura que representa un punto en el plano cartesiano.
struct point2d{
    double x;
    double y;
    point2d(){
        x = 0; y = 0;
    }
    point2d(double x,double y): x(x), y(y) {}


};