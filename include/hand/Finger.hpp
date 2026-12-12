#pragma once
#include <array>
#include "geometry/Point2D.hpp"
#include "geometry/AngularLimits.hpp"

constexpr double FINGER_PI = 3.14159265358979323846;



// Clase generica que representa un dedo planar de n segmentos
// rigidos conectados mediante articulaciones rotacionales.
// El numero de segmentos se establece en tiempo de compilacion.
template <int n>
class Finger{
    private:
        //Valida las longitudes, restricciones y angulos del dedo.
        void ValidateParameters() const;

        // Validacion del numero de segmentos en tiempo de compilacion.
        static_assert(n > 0, "El dedo debe tener al menos un segmento");
        // Longitudes de los n segmentos del dedo.
        std::array<double, n> L;

        // Angulos relativos de las n articulaciones en radianes.
        std::array<double, n> Angles;

        // Posiciones de las articulaciones y de la punta del dedo.
        // Pos[0]: base del dedo.
        // Pos[i]: extremo del segmento i, para i = 1,...,n.
        // Pos[n]: punta del dedo.
        std::array<point2d, n + 1> Pos;

        //Restricciones Articulares
        std::array<AngularLimits, n> AllowedAngles;

        // Calcula y actualiza las posiciones de la cadena cinematica
        // utilizando las longitudes, los angulos relativos
        // y la posicion de la base.
        void ForwardKinematics();

    public:
        // Constructor: recibe las longitudes de los segmentos,
        // los angulos iniciales y la posicion de la base del dedo.
        Finger(std::array<double, n> L,
               std::array<double, n> Angles,
               point2d Base);


        // Constructor: recibe las longitudes de los segmentos,
        // los angulos iniciales, la posicion de la base del dedo.
        // restricciones angulares para ese dedo
        Finger(std::array<double, n> L,
               std::array<double, n> Angles,
               std::array<AngularLimits, n> restrictions,
               point2d Base);
        // Constructor: recibe las longitudes de los segmentos,
        // los angulos iniciales Yrestricciones angulares para
        // ese dedo, la posicion base se coloca por defecto en (0,0)
        Finger(std::array<double, n> L,
               std::array<double, n> Angles,
               std::array<AngularLimits, n> restrictions);
        //Constructor por defecto
        Finger();

        // Metodos Get

        // Retorna los angulos actuales de las articulaciones.
        std::array<double, n> GetAngles() const;

        // Retorna las longitudes de los segmentos.
        std::array<double, n> GetLengths() const;

        // Retorna las n + 1 posiciones del dedo en el plano.
        std::array<point2d, n + 1> GetPos() const;

        // Metodos Set

        // Modifica el angulo de la articulacion i, en radianes.
        // El indice debe satisfacer 0 <= i < n.
        // Actualiza las posiciones mediante cinematica directa.
        void SetAngle(int i, double angle);
};

// Incluimos las implementaciones de los metodos de la plantilla.
#include "Finger.tpp"