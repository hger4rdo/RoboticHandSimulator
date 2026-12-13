#include "interpolation/CubicSpline.hpp"

#include <cmath>
#include <stdexcept>

// Constructor con condiciones naturales.
CubicSpline::CubicSpline(
    const std::vector<double>& nodes,
    const std::vector<double>& values
)
    : nodes_(nodes)
{
    Build(values, true, 0.0, 0.0);
}

// Constructor con velocidades especificadas.
CubicSpline::CubicSpline(
    const std::vector<double>& nodes,
    const std::vector<double>& values,
    EndpointVelocities velocities
)
    : nodes_(nodes)
{
    Build(values, false, velocities.initial, velocities.final);
}

void CubicSpline::Build(
    const std::vector<double>& values,
    bool natural,
    double initialVelocity,
    double finalVelocity
)
{
    const std::size_t n = nodes_.size();

    // Validación de los datos.
    if (n < 2 || values.size() != n) {
        throw std::invalid_argument(
            "Se requieren al menos dos nodos y un valor por nodo."
        );
    }

    for (std::size_t i = 0; i < n; ++i) {
        if (!std::isfinite(nodes_[i]) ||
            !std::isfinite(values[i])) {
            throw std::invalid_argument(
                "Los nodos y valores deben ser finitos."
            );
        }

        if (i > 0 && nodes_[i] <= nodes_[i - 1]) {
            throw std::invalid_argument(
                "Los nodos deben ser estrictamente crecientes."
            );
        }
    }

    if (!natural &&
        (!std::isfinite(initialVelocity) ||
         !std::isfinite(finalVelocity))) {
        throw std::invalid_argument(
            "Las velocidades deben ser finitas."
        );
    }

    // Distancias entre nodos y pendientes de las secantes.
    std::vector<double> h(n - 1);
    std::vector<double> slopes(n - 1);

    for (std::size_t i = 0; i < n - 1; ++i) {
        h[i] = nodes_[i + 1] - nodes_[i];
        slopes[i] = (values[i + 1] - values[i]) / h[i];

        if (!std::isfinite(h[i]) || !std::isfinite(slopes[i])) {
            throw std::overflow_error(
                "No se pueden representar las distancias o pendientes."
            );
        }
    }

    // Tres diagonales del sistema y término independiente.
    std::vector<double> lower(n, 0.0);
    std::vector<double> diagonal(n, 0.0);
    std::vector<double> upper(n, 0.0);
    std::vector<double> rhs(n, 0.0);

    // Ecuaciones de los nodos interiores.
    for (std::size_t i = 1; i < n - 1; ++i) {
        lower[i] = h[i - 1];
        diagonal[i] = 2.0 * (h[i - 1] + h[i]);
        upper[i] = h[i];

        rhs[i] = 3.0 * (slopes[i] - slopes[i - 1]);
    }

    // Condiciones de frontera.
    if (natural) {
        // c[0] = c[n-1] = 0.
        diagonal[0] = 1.0;
        diagonal[n - 1] = 1.0;
    } else {
        // S'(x[0]) = initialVelocity.
        diagonal[0] = 2.0 * h[0];
        upper[0] = h[0];
        rhs[0] = 3.0 * (slopes[0] - initialVelocity);

        // S'(x[n-1]) = finalVelocity.
        lower[n - 1] = h[n - 2];
        diagonal[n - 1] = 2.0 * h[n - 2];
        rhs[n - 1] =
            3.0 * (finalVelocity - slopes[n - 2]);
    }

    // Algoritmo de Thomas: eliminación hacia adelante.
    for (std::size_t i = 1; i < n; ++i) {
        const double pivot = diagonal[i - 1];

        if (!std::isfinite(pivot) || pivot <= 0.0) {
            throw std::runtime_error(
                "Pivote no valido en el sistema del spline."
            );
        }

        const double factor = lower[i] / pivot;

        diagonal[i] -= factor * upper[i - 1];
        rhs[i] -= factor * rhs[i - 1];
    }

    // Sustitución hacia atrás.
    c_.resize(n);

    for (std::size_t remaining = n; remaining > 0; --remaining) {
        const std::size_t i = remaining - 1;

        if (!std::isfinite(diagonal[i]) || diagonal[i] <= 0.0) {
            throw std::runtime_error(
                "Pivote no valido en el sistema del spline."
            );
        }

        double value = rhs[i];

        if (i + 1 < n) {
            value -= upper[i] * c_[i + 1];
        }

        c_[i] = value / diagonal[i];

        if (!std::isfinite(c_[i])) {
            throw std::overflow_error(
                "No se pueden representar los coeficientes del spline."
            );
        }
    }

    // Coeficientes de cada intervalo.
    a_.resize(n - 1);
    b_.resize(n - 1);
    d_.resize(n - 1);

    for (std::size_t i = 0; i < n - 1; ++i) {
        a_[i] = values[i];

        b_[i] = slopes[i]
              - (h[i] / 3.0) * (2.0 * c_[i] + c_[i + 1]);

        d_[i] = ((c_[i + 1] - c_[i]) / h[i]) / 3.0;

        if (!std::isfinite(b_[i]) || !std::isfinite(d_[i])) {
            throw std::overflow_error(
                "No se pueden representar los coeficientes del spline."
            );
        }
    }
}

double CubicSpline::Evaluate(double x) const
{
    if (nodes_.size() < 2) {
        throw std::logic_error(
            "El spline no contiene nodos validos."
        );
    }

    if (!std::isfinite(x)) {
        throw std::invalid_argument(
            "El punto de evaluacion debe ser finito."
        );
    }

    if (x < nodes_.front() || x > nodes_.back()) {
        throw std::out_of_range(
            "El punto esta fuera del dominio del spline."
        );
    }

    // Buscamos el intervalo mediante búsqueda binaria.
    std::size_t left = 0;
    std::size_t right = nodes_.size() - 1;

    while (right - left > 1) {
        const std::size_t mid = left + (right - left) / 2;

        if (x < nodes_[mid]) {
            right = mid;
        } else {
            left = mid;
        }
    }

    // left identifica el polinomio que debemos evaluar.
    const double dx = x - nodes_[left];

    return a_[left] + dx * (
        b_[left] + dx * (c_[left] + dx * d_[left])
    );
}