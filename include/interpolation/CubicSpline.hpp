#pragma once

#include <vector>

class CubicSpline {
public:
    // Velocidades en los extremos del intervalo.
    struct EndpointVelocities {
        double initial;
        double final;
    };

    // Spline natural: segunda derivada cero en los extremos.
    CubicSpline(
        const std::vector<double>& nodes,
        const std::vector<double>& values
    );

    // Spline con primera derivada especificada en los extremos.
    CubicSpline(
        const std::vector<double>& nodes,
        const std::vector<double>& values,
        EndpointVelocities velocities
    );

    // Evalúa dentro del intervalo [nodes.front(), nodes.back()].
    double Evaluate(double x) const;

private:
    // Nodos: n elementos.
    std::vector<double> nodes_;

    // Coeficientes por intervalo: n-1 elementos.
    std::vector<double> a_;
    std::vector<double> b_;
    std::vector<double> d_;

    // Mitad de la segunda derivada en cada nodo: n elementos.
    std::vector<double> c_;

    //Metodo para tener la construccion para ambos constructores
    void Build(
    const std::vector<double>& values,
    bool natural,
    double initialVelocity,
    double finalVelocity
    );

};