#pragma once

#include <array>

#include "hand/Finger.hpp"
#include "geometry/Pose3D.hpp"
#include "geometry/Point3D.hpp"

// Representa un dedo planar inmerso en el espacio tridimensional.
// Reutiliza la cinemática directa de Finger mediante composición.
//
// n: número de segmentos del dedo.
//
// Convenciones:
// - El plano de referencia inicial es XZ.
// - La orientación corresponde a una rotación alrededor del eje Z.
// - Todos los ángulos se expresan en radianes.

template <int n>
class SpatialFinger {
private:
    Finger<n> finger;  // Modelo cinemático bidimensional.
    pose3d pose;       // Posición de anclaje y orientación espacial.
    double theta0; //Orientacion Inicial del modelo
    AngularLimits orientationLimits; //Limites de rotacion
public:

    // Constructor

    // Construye un dedo espacial a partir de un modelo planar
    // y una pose inicial, almacenando una copia de ambos.
    SpatialFinger(const Finger<n>& finger,
                  const pose3d& pose,
                  const AngularLimits &orientationLimits);

     // Constructor con limites por defecto
    SpatialFinger(const Finger<n>& finger,
                  const pose3d& pose);

    // Setters

    // Modifica el ángulo de la articulación i y actualiza
    // la cinemática directa del dedo planar.
    void SetAngle(int i, double angle);

    // Modifica la orientación del plano del dedo alrededor
    // del eje Z, conservando su geometría local.
    void SetOrientation(double theta);

    // Modifica la posición de anclaje del dedo en el espacio 3D.
    void SetOrigin(point3d position);

    // Actualiza simultáneamente la posición de anclaje
    // y la orientación espacial del dedo.
    void SetPose(const pose3d& pose);

    // Getters

    // Retorna la pose actual del dedo.
    pose3d GetPose() const;

    // Retorna las n+1 posiciones tridimensionales del dedo.
    // Aplica una rotación y una traslación a las posiciones
    // planares relativas a su base.
    // La primera posición coincide siempre con pose.base.
    std::array<point3d, n + 1> GetPositions3D() const;

    // Retorna las n+1 posiciones del modelo cinemático planar,
    // sin aplicar ninguna transformación espacial.
    std::array<point2d, n + 1> GetPositions2D() const;

    // Retorna los n angulos del modelo cinemático planar,
    std::array<double, n> GetAngles() const;

    //Retorna el angulo incial de la posicion
    double GetInitAngle() const;

};

// Implementación de los métodos de la clase plantilla.
#include "SpatialFinger.tpp"