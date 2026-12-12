#pragma once

#include <raylib.h>
#include <algorithm>

#include "geometry/Utils.hpp"
#include "hand/SpatialFinger.hpp"
#include "rendering/FingerStyle.hpp"
#include "rendering/RaylibUtils.hpp"


// Dibuja un dedo conservando sus proporciones geométricas.
template<int n>
void DrawFinger(
    const SpatialFinger<n>& finger,
    const FingerStyle& style = FingerStyle{}
){

    static_assert(n > 0, "El dedo debe tener al menos una falange");

    // Obtenemos las posiciones tridimensionales.
    auto pos = finger.GetPositions3D();

    // Calculamos la longitud de la falange más pequeña.
    double minLength = Distance3D(pos[0], pos[1]);

    for(int i = 1; i < n; i++){

        double length = Distance3D(pos[i], pos[i + 1]);

        minLength = std::min(minLength, length);
    }

    // Radios iniciales proporcionales al tamaño del dedo.
    const double jointRadius = style.jointRatio * minLength;
    const double segmentRadius = style.segmentRatio * minLength;

    // Dibujamos las articulaciones y las falanges.
    for(int i = 0; i <= n; i++){

        // Posición relativa dentro de la cadena cinemática.
        double t = static_cast<double>(i) / n;

        // Factor de reducción del grosor.
        double factor = 1.0 - style.taper * t;

        // Radio de la articulación actual.
        float currentJointRadius =
            static_cast<float>(jointRadius * factor);

        // Dibujamos la articulación.
        DrawSphere(
            ToVector3(pos[i]),
            currentJointRadius,
            style.jointColor
        );

        // Dibujamos la falange si existe un punto siguiente.
        if(i < n){

            // Factor de reducción del siguiente extremo.
            double nextT = static_cast<double>(i + 1) / n;
            double nextFactor = 1.0 - style.taper * nextT;

            // Radios inicial y final de la falange.
            float startRadius =
                static_cast<float>(segmentRadius * factor);

            float endRadius =
                static_cast<float>(segmentRadius * nextFactor);

            DrawCylinderEx(
                ToVector3(pos[i]),
                ToVector3(pos[i + 1]),
                startRadius,
                endRadius,
                style.sides,
                style.segmentColor
            );
        }
    }
}