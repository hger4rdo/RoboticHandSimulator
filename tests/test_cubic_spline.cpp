#include "interpolation/CubicSpline.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

void CheckNear(double actual, double expected)
{
    if (!std::isfinite(actual) ||
        std::abs(actual - expected) > 1e-9) {
        throw std::runtime_error("Resultado numerico incorrecto.");
    }
}

// Con dos puntos, el spline natural debe ser una recta.
void TestNaturalLine()
{
    CubicSpline spline(
        {0.0, 2.0},
        {1.0, 5.0}
    );

    // Recta esperada: y = 1 + 2x.
    CheckNear(spline.Evaluate(0.0), 1.0);
    CheckNear(spline.Evaluate(0.5), 2.0);
    CheckNear(spline.Evaluate(1.0), 3.0);
    CheckNear(spline.Evaluate(2.0), 5.0);
}

// Comprueba una curva natural con un nodo interior.
void TestNaturalCurve()
{
    CubicSpline spline(
        {0.0, 1.0, 2.0},
        {0.0, 1.0, 0.0}
    );

    CheckNear(spline.Evaluate(0.0), 0.0);
    CheckNear(spline.Evaluate(1.0), 1.0);
    CheckNear(spline.Evaluate(2.0), 0.0);

    // Valores del spline natural calculados analíticamente.
    CheckNear(spline.Evaluate(0.5), 0.6875);
    CheckNear(spline.Evaluate(1.5), 0.6875);
}

// Con velocidades correctas, debe reproducir y = x³.
void TestSpecifiedVelocities()
{
    CubicSpline spline(
        {0.0, 0.5, 2.0},
        {0.0, 0.125, 8.0},
        CubicSpline::EndpointVelocities{0.0, 12.0}
    );

    // y' = 3x²: velocidad inicial 0 y final 12.
    for (int i = 0; i <= 20; ++i) {
        const double x = i / 10.0;
        CheckNear(spline.Evaluate(x), x * x * x);
    }
}

// Movimiento entre 0 y 1 con reposo en ambos extremos.
void TestRestingEndpoints()
{
    CubicSpline spline(
        {0.0, 1.0},
        {0.0, 1.0},
        CubicSpline::EndpointVelocities{0.0, 0.0}
    );

    // Polinomio esperado: 3t² - 2t³.
    for (int i = 0; i <= 10; ++i) {
        const double t = i / 10.0;
        const double expected = 3.0 * t * t - 2.0 * t * t * t;

        CheckNear(spline.Evaluate(t), expected);
    }
}

void TestRepeatedNodes()
{
    try {
        CubicSpline spline(
            {0.0, 1.0, 1.0},
            {0.0, 0.5, 1.0}
        );
    } catch (const std::invalid_argument&) {
        return;
    }

    throw std::runtime_error("Se aceptaron nodos repetidos.");
}

void TestOutsideDomain()
{
    CubicSpline spline({0.0, 1.0}, {0.0, 1.0});

    try {
        spline.Evaluate(1.5);
    } catch (const std::out_of_range&) {
        return;
    }

    throw std::runtime_error("Se acepto un punto fuera del dominio.");
}

int main()
{
    TestNaturalLine();
    TestNaturalCurve();
    TestSpecifiedVelocities();
    TestRestingEndpoints();
    TestRepeatedNodes();
    TestOutsideDomain();

    std::cout << "Todas las pruebas de CubicSpline pasaron.\n";
    return 0;
}