#pragma once

#include <raylib.h>

#include "hand/Hand.hpp"

#include "rendering/FingerStyle.hpp"
#include "rendering/HandRenderer.hpp"
#include "rendering/SceneRenderer.hpp"
#include "rendering/HandHUD.hpp"

#include "controllers/HandController.hpp"
#include "controllers/HandAnimationController.hpp"
#include "controllers/HandMotionPresets.hpp"

/**
 * @brief Ejecuta la visualización interactiva de la mano.
 *
 * @param hand Mano que se modifica mediante teclado o animaciones.
 * @param style Configuración visual utilizada para dibujar la mano.
 * @param animation Controlador que almacena y reproduce los splines.
 *
 * La ventana debe estar inicializada antes de llamar a esta función.
 *
 * En cada fotograma:
 * 1. Revisamos si se solicita una nueva animación.
 * 2. Actualizamos la animación o procesamos el control manual.
 * 3. Procesamos el botón para cambiar de cámara.
 * 4. Dibujamos la escena y la interfaz.
 *
 * La función termina cuando WindowShouldClose() indica que debemos salir.
 * El cierre de la ventana queda a cargo del código que llamó a HandView.
 */
inline void HandView(
    Hand& hand,
    const FingerStyle& style,
    HandAnimationController& animation
)
{
    // =========================================================
    // CONFIGURACIÓN INICIAL
    // Se ejecuta una sola vez al entrar en HandView.
    // =========================================================

    // Cámara lateral: posición de la cámara y punto hacia el que mira.
    const Camera3D sideCamera = CreateCamera(
        {2.0f, -10.0f, 12.0f},
        {3.0f, 0.0f, 1.0f}
    );

    // Cámara frontal.
    const Camera3D frontCamera = CreateCamera(
        {3.0f, 0.0f, 15.0f},
        {5.0f, 0.0f, 0.0f}
    );

    // Comenzamos mostrando la cámara frontal.
    bool frontView = true;

    // Estado del control manual: dedo y articulación seleccionados,
    // además de las velocidades utilizadas por el teclado.
    // Se conserva entre fotogramas porque está fuera del while.
    HandControlState state;

    // =========================================================
    // BUCLE PRINCIPAL
    // Cada vuelta procesa y dibuja un fotograma.
    // =========================================================

    while (!WindowShouldClose()) {

        // -----------------------------------------------------
        // 1. SELECCIÓN DE ANIMACIONES
        // -----------------------------------------------------

        // Indica si EN ESTE FOTOGRAMA comenzó una nueva animación.
        // Se reinicia a false en cada vuelta del bucle.
        bool started = false;

        // IsKeyPressed detecta una pulsación, no todos los fotogramas
        // durante los cuales se mantiene presionada la tecla.
        //
        // MoveTo:
        // - Consulta los ángulos actuales de la mano.
        // - Construye un spline por articulación incluida en la pose.
        // - Guarda las trayectorias en el controlador.
        // - Reinicia su reloj y activa la reproducción.
        //
        // Los splines se construyen al solicitar el movimiento,
        // no en cada fotograma.
        //
        // El último argumento es la duración en segundos.
        // Para el mismo recorrido, una duración menor produce
        // mayores velocidades y aceleraciones.

        if (IsKeyPressed(KEY_F1)) {
            // Lleva los cinco dedos a la pose abierta.
            animation.MoveTo(
                hand,
                HandMotionPresets::Open(hand.GetThumb().GetInitAngle()),
                1.5
            );

            started = true;
        }
        else if (IsKeyPressed(KEY_F2)) {
            // Mueve únicamente las articulaciones del índice.
            animation.MoveTo(
                hand,
                HandMotionPresets::IndexFlexion(),
                1.5
            );

            started = true;
        }
        else if (IsKeyPressed(KEY_F3)) {
            // Lleva la mano a la pose definida para el cierre palmar.
            animation.MoveTo(
                hand,
                HandMotionPresets::Palmar(),
                1.5
            );

            started = true;
        }
        else if (IsKeyPressed(KEY_F4)) {
            // Lleva la mano a la pose definida para la pinza.
            animation.MoveTo(
                hand,
                HandMotionPresets::Pinch(),
                1.5
            );

            started = true;
        }

        // Las teclas anteriores también se revisan durante una
        // animación: permiten reemplazarla por otra que comienza
        // desde los ángulos actuales.

        // -----------------------------------------------------
        // 2. ACTUALIZACIÓN DE LA MANO
        // -----------------------------------------------------

        if (animation.IsPlaying()) {

            // En el primer fotograma usamos dt = 0 para aplicar
            // exactamente el punto inicial de la nueva trayectoria.
            //
            // En los siguientes fotogramas usamos el tiempo
            // transcurrido que proporciona Raylib, en segundos.
            // Así el movimiento depende del tiempo, no del número
            // de fotogramas dibujados.
            const double dt = started
                ? 0.0
                : static_cast<double>(GetFrameTime());

            // Update avanza el reloj compartido, evalúa los splines
            // almacenados y aplica sus ángulos con Hand::SetAngle.
            //
            // Al alcanzar la duración, aplica el último punto
            // y desactiva la reproducción.
            animation.Update(hand, dt);

        } else {

            // Solo procesamos el movimiento manual cuando no hay
            // una animación activa. Esto evita que ambos controles
            // escriban ángulos sobre la mano en el mismo fotograma.
            HandleHandInput(hand, state);
        }

        // -----------------------------------------------------
        // 3. BOTÓN PARA CAMBIAR DE CÁMARA
        // -----------------------------------------------------

        // Rectángulo centrado horizontalmente, cerca del borde inferior.
        // Se calcula en cada fotograma con el tamaño actual de ventana.
        Rectangle viewButton = {
            GetScreenWidth() / 2.0f - 130.0f,
            GetScreenHeight() - 65.0f,
            260.0f,
            45.0f
        };

        // Detectamos si el cursor está dentro del botón.
        bool hovered = CheckCollisionPointRec(
            GetMousePosition(),
            viewButton
        );

        // Un clic sobre el botón alterna entre ambas cámaras.
        if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            frontView = !frontView;
        }

        // Seleccionamos la cámara mediante una referencia:
        // utilizamos una de las existentes sin copiarla.
        const Camera3D& camera =
            frontView ? frontCamera : sideCamera;

        // -----------------------------------------------------
        // 4. DIBUJO DEL FOTOGRAMA
        // La mano ya fue actualizada antes de llegar aquí.
        // -----------------------------------------------------

        BeginDrawing();

            // Limpiamos el contenido del fotograma anterior.
            ClearBackground(RAYWHITE);

            // Activamos la proyección 3D de la cámara seleccionada.
            BeginMode3D(camera);

                DrawGridXY();
                DrawAxes();

                // Dibujamos la geometría correspondiente a los
                // ángulos actuales de la mano.
                DrawHand(hand, style);

            EndMode3D();

            // A partir de aquí dibujamos la interfaz en coordenadas
            // 2D de pantalla, independiente de la cámara.
            DrawHandHUD(hand, state);

            // Fondo del botón: cambia de color al pasar el cursor.
            DrawRectangleRec(
                viewButton,
                hovered ? LIGHTGRAY : WHITE
            );

            // Contorno del botón.
            DrawRectangleLinesEx(
                viewButton,
                1.0f,
                GRAY
            );

            // El texto anuncia la vista a la que cambiaremos,
            // no la que se está mostrando actualmente.
            const char* text = frontView
                ? "Switch to side view"
                : "Switch to front view";

            const int fontSize = 20;

            // Medimos el texto para centrarlo dentro del botón.
            const int textWidth = MeasureText(text, fontSize);

            DrawText(
                text,
                viewButton.x + (viewButton.width - textWidth) / 2,
                viewButton.y + (viewButton.height - fontSize) / 2,
                fontSize,
                DARKGRAY
            );

        EndDrawing();
    }
}