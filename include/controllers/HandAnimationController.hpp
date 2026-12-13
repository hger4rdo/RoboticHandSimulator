#pragma once

#include <cmath>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "hand/Hand.hpp"
#include "interpolation/CubicSpline.hpp"

// Pose objetivo de la mano.
struct HandPose {
    // Ángulos de flexión por dedo, en radianes.
    // Pulgar: 2 ángulos. Otros dedos: 3 ángulos.
    // Los dedos omitidos conservan sus ángulos actuales.
    std::unordered_map<std::string, std::vector<double>> joints;

    // Orientación absoluta del pulgar alrededor de Z, en radianes.
    // Si se omite, el controlador no modifica esa orientación.
    std::optional<double> thumbOrientation = std::nullopt;
};

class HandAnimationController {
public:
    // Construye una transición desde la posición actual.
    // No modifica la mano: prepara los splines para Update.
    void MoveTo(
        const Hand& hand,
        const HandPose& target,
        double duration
    )
    {
        if (!std::isfinite(duration) || duration <= 0.0) {
            throw std::invalid_argument(
                "La duracion debe ser finita y positiva."
            );
        }

        // Preparamos todas las trayectorias antes de reemplazar
        // la animación anterior. Si la construcción falla,
        // conservamos las trayectorias y el reloj anteriores.
        std::vector<JointTrack> newTracks;
        std::optional<CubicSpline> newThumbOrientationTrack;

        // -----------------------------------------------------
        // TRAYECTORIAS DE FLEXIÓN
        // Un spline por articulación incluida en la pose.
        // -----------------------------------------------------

        for (const auto& entry : target.joints) {
            const std::string& finger = entry.first;
            const std::vector<double>& angles = entry.second;

            const bool isThumb = finger == "thumb";
            const std::size_t jointCount = isThumb ? 2 : 3;

            if (angles.size() != jointCount) {
                throw std::invalid_argument(
                    "Cantidad incorrecta de angulos para " + finger
                );
            }

            for (std::size_t joint = 0; joint < jointCount; ++joint) {
                // GetFinger también verifica que el dedo exista.
                const double initialAngle = isThumb
                    ? hand.GetThumb().GetAngles()[joint]
                    : hand.GetFinger(finger).GetAngles()[joint];

                // Velocidad inicial y final iguales a cero.
                CubicSpline spline(
                    {0.0, duration},
                    {initialAngle, angles[joint]},
                    CubicSpline::EndpointVelocities{0.0, 0.0}
                );

                newTracks.push_back(JointTrack{
                    finger,
                    static_cast<int>(joint),
                    std::move(spline)
                });
            }
        }

        // -----------------------------------------------------
        // TRAYECTORIA OPCIONAL DE ORIENTACIÓN DEL PULGAR
        // -----------------------------------------------------

        if (target.thumbOrientation.has_value()) {
            const double initialOrientation =
                hand.GetThumb().GetPose().theta;

            // Construimos el spline directamente dentro del optional.
            // El objetivo es una orientación absoluta, no un incremento.
            newThumbOrientationTrack.emplace(
                std::vector<double>{0.0, duration},
                std::vector<double>{
                    initialOrientation,
                    target.thumbOrientation.value()
                },
                CubicSpline::EndpointVelocities{0.0, 0.0}
            );
        }

        // Todas las trayectorias se construyeron correctamente.
        tracks_ = std::move(newTracks);

        // Si la nueva pose no incluye orientación, esta asignación
        // elimina cualquier spline de orientación anterior.
        thumbOrientationTrack_ =
            std::move(newThumbOrientationTrack);

        time_ = 0.0;
        duration_ = duration;

        // Una animación puede contener flexión, orientación o ambas.
        playing_ =
            !tracks_.empty() ||
            thumbOrientationTrack_.has_value();
    }

    // Avanza el reloj y aplica los valores de los splines a la mano.
    void Update(Hand& hand, double dt)
    {
        if (!std::isfinite(dt) || dt < 0.0) {
            throw std::invalid_argument(
                "El incremento de tiempo debe ser finito y no negativo."
            );
        }

        if (!playing_) {
            return;
        }

        // Limitamos el reloj al final del dominio de los splines.
        const double remaining = duration_ - time_;

        if (dt >= remaining) {
            time_ = duration_;
        } else {
            time_ += dt;
        }

        // Aplicamos la flexión de las articulaciones.
        for (const JointTrack& track : tracks_) {
            hand.SetAngle(
                track.finger,
                track.joint,
                track.spline.Evaluate(time_)
            );
        }

        // Aplicamos la orientación del pulgar, si está animada.
        // Usa el mismo reloj que las trayectorias de flexión.
        if (thumbOrientationTrack_.has_value()) {
            hand.SetOrientation(
                "thumb",
                thumbOrientationTrack_->Evaluate(time_)
            );
        }

        // Terminamos después de aplicar los valores finales.
        if (time_ >= duration_) {
            playing_ = false;
        }
    }

    // Pausa sin borrar las trayectorias ni reiniciar el reloj.
    void Pause()
    {
        playing_ = false;
    }

    // Continúa una animación que todavía no ha terminado.
    void Resume()
    {
        const bool hasTracks =
            !tracks_.empty() ||
            thumbOrientationTrack_.has_value();

        if (hasTracks && time_ < duration_) {
            playing_ = true;
        }
    }

    bool IsPlaying() const
    {
        return playing_;
    }

private:
    // Trayectoria de flexión de una articulación.
    struct JointTrack {
        std::string finger;
        int joint;
        CubicSpline spline;
    };

    std::vector<JointTrack> tracks_;

    // Vacío cuando la animación no modifica la orientación.
    std::optional<CubicSpline> thumbOrientationTrack_;

    // Reloj compartido por todas las trayectorias.
    double time_ = 0.0;
    double duration_ = 0.0;

    bool playing_ = false;
};