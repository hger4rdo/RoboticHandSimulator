#pragma once

#include "hand/SpatialFinger.hpp"
#include <string>
#include <unordered_map>
#include <vector>

// Definimos la clase Hand
class Hand {
private:
    // Pulgar
    SpatialFinger<2> thumb;

    // Diccionario para los dedos de 3 falanges
    std::unordered_map<std::string, SpatialFinger<3>> fingers;

public:
    // Constructor
    Hand(
        const SpatialFinger<2>& thumb,
        const SpatialFinger<3>& index,
        const SpatialFinger<3>& middle,
        const SpatialFinger<3>& ring,
        const SpatialFinger<3>& pinky
    );

    // SETTERS

    // Modifica el angulo de una articulacion
    void SetAngle(const std::string& name, int i, double angle);

    // Modifica todos los angulos de un dedo
    void SetAngles(const std::string& name,
                   const std::vector<double>& angles);

    // Modifica la orientacion espacial de un dedo
    void SetOrientation(const std::string& name, double theta);

    // GETTERS

    // Retorna el pulgar
    const SpatialFinger<2>& GetThumb() const;

    // Retorna un dedo de tres falanges
    const SpatialFinger<3>& GetFinger(const std::string& name) const;

    // Retorna el diccionario de dedos de tres falanges
    const std::unordered_map<std::string, SpatialFinger<3>>&
        GetFingers() const;

    // Restaura la configuracion inicial de la mano
    void Reset();
};