#pragma once

#include <stdexcept>

// Estructura que representa las restricciones mínimas
// y máximas de cada articulación.
struct AngularLimits {

    double min_angle;
    double max_angle;

    // Constructor parametrizado.
    AngularLimits(double min, double max)
        : min_angle(min), max_angle(max)
    {
        Validate(min, max);
    }

    // Constructor por defecto.
    AngularLimits()
        : AngularLimits(0.0, 3.14159265358979323846 / 2.0)
    {}

private:

    // Validación de límites angulares.
    static void Validate(double min, double max){

        if(min > max){
            throw std::invalid_argument(
                "Invalid angular limits: min_angle > max_angle"
            );
        }
    }
};