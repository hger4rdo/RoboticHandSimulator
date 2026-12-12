#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

#include "geometry/Point2D.hpp"
#include "geometry/Point3D.hpp"
#include "geometry/Pose3D.hpp"
#include "hand/Finger.hpp"
#include "hand/SpatialFinger.hpp"

namespace {

constexpr double PI = 3.14159265358979323846;
constexpr double TOL = 1e-9;

// Límites amplios para las pruebas puramente geométricas.
// Las restricciones específicas se comprueban en pruebas separadas.
const AngularLimits FLEX(0.0, PI);
const AngularLimits WIDE_ORIENTATION(-PI, PI);

// Verifica una condición incluso cuando se compila en modo Release.
void Check(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

bool IsEqual(double a, double b) {
    return std::abs(a - b) < TOL;
}

// Comprueba las coordenadas de un punto planar o espacial.
void CheckPoint(point2d p, double x, double y) {
    Check(IsEqual(p.x, x) && IsEqual(p.y, y),
          "Coordenadas 2D incorrectas");
}

void CheckPoint(point3d p, double x, double y, double z) {
    Check(IsEqual(p.x, x) && IsEqual(p.y, y) && IsEqual(p.z, z),
          "Coordenadas 3D incorrectas");
}

// Distancia euclidiana entre dos articulaciones en 3D.
double Distance(point3d a, point3d b) {
    return std::hypot(a.x - b.x, a.y - b.y, a.z - b.z);
}

// 1. Dedo extendido, sin rotación ni traslación.
void TestIdentity() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    SpatialFinger<3> spatial(finger, pose3d({0, 0, 0}, 0), WIDE_ORIENTATION);

    auto pos = spatial.GetPositions3D();
    CheckPoint(pos[0], 0, 0, 0);
    CheckPoint(pos[1], 3, 0, 0);
    CheckPoint(pos[2], 5, 0, 0);
    CheckPoint(pos[3], 6, 0, 0);
}

// 2. Una traslación desplaza todas las articulaciones por igual.
void TestTranslation() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    SpatialFinger<3> spatial(finger, pose3d({1, -2, 4}, 0), WIDE_ORIENTATION);

    auto pos = spatial.GetPositions3D();
    CheckPoint(pos[0], 1, -2, 4);
    CheckPoint(pos[1], 4, -2, 4);
    CheckPoint(pos[2], 6, -2, 4);
    CheckPoint(pos[3], 7, -2, 4);
}

// 3. Rotaciones positivas y negativas alrededor del eje Z.
void TestRotation() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    SpatialFinger<3> spatial(finger, pose3d({0, 0, 0}, PI / 2), WIDE_ORIENTATION);

    auto pos = spatial.GetPositions3D();
    CheckPoint(pos[0], 0, 0, 0);
    CheckPoint(pos[1], 0, 3, 0);
    CheckPoint(pos[2], 0, 5, 0);
    CheckPoint(pos[3], 0, 6, 0);

    spatial.SetOrientation(-PI / 2);
    pos = spatial.GetPositions3D();
    CheckPoint(pos[1], 0, -3, 0);
    CheckPoint(pos[3], 0, -6, 0);

    spatial.SetOrientation(PI);
    pos = spatial.GetPositions3D();
    CheckPoint(pos[1], -3, 0, 0);
    CheckPoint(pos[3], -6, 0, 0);
}

// 4. Dedo flexionado con rotación y traslación simultáneas.
void TestBentFinger() {
    Finger<3> finger({3, 2, 1}, {0, PI / 2, 0}, {FLEX, FLEX, FLEX});
    SpatialFinger<3> spatial(finger, pose3d({1, 2, 3}, PI / 4), WIDE_ORIENTATION);

    const double d = 3.0 / std::sqrt(2.0);
    auto pos = spatial.GetPositions3D();
    CheckPoint(pos[0], 1, 2, 3);
    CheckPoint(pos[1], 1 + d, 2 + d, 3);
    CheckPoint(pos[2], 1 + d, 2 + d, 5);
    CheckPoint(pos[3], 1 + d, 2 + d, 6);
}

// 5. El anclaje espacial no modifica la geometría planar.
// La API nueva de Finger recibe límites en lugar del origen 2D.
void TestSpatialAnchor() {
    Finger<3> finger({3, 2, 1}, {0, PI / 2, 0}, {FLEX, FLEX, FLEX});
    const double theta = PI / 3;
    SpatialFinger<3> s1(finger, pose3d({0, 0, 0}, theta),
                        WIDE_ORIENTATION);
    SpatialFinger<3> s2(finger, pose3d({2, 3, -1}, theta),
                        WIDE_ORIENTATION);

    auto a = s1.GetPositions3D();
    auto b = s2.GetPositions3D();
    CheckPoint(b[0], 2, 3, -1);

    for (std::size_t i = 0; i < a.size(); ++i) {
        CheckPoint(b[i], a[i].x + 2, a[i].y + 3, a[i].z - 1);
    }

    // El getter 2D conserva las coordenadas del Finger original.
    auto local = s2.GetPositions2D();
    auto expected = finger.GetPos();
    for (std::size_t i = 0; i < local.size(); ++i) {
        CheckPoint(local[i], expected[i].x, expected[i].y);
    }
}

// 6. Las rotaciones y traslaciones conservan las longitudes.
void TestLengthPreservation() {
    const std::array<double, 3> lengths{3, 2, 1};
    Finger<3> finger(lengths, {PI / 6, PI / 4, PI / 3}, {FLEX, FLEX, FLEX});
    SpatialFinger<3> spatial(finger, pose3d({-1, 2, 4}, 0), WIDE_ORIENTATION);

    for (double theta : {0.0, PI / 4, -PI / 2, PI, -PI}) {
        spatial.SetOrientation(theta);
        Check(IsEqual(spatial.GetPose().theta, theta),
              "No se aplico la orientacion solicitada");
        auto pos = spatial.GetPositions3D();

        for (std::size_t i = 0; i < lengths.size(); ++i) {
            Check(IsEqual(Distance(pos[i], pos[i + 1]), lengths[i]),
                  "La transformacion modifico la longitud de un segmento");
        }
    }
}

// 7. Los setters de pose no modifican la cinemática planar.
void TestPoseSetters() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    SpatialFinger<3> spatial(finger, pose3d({0, 0, 0}, 0), WIDE_ORIENTATION);
    auto before = spatial.GetPositions2D();

    spatial.SetOrigin({1, 2, 3});
    auto pose = spatial.GetPose();
    CheckPoint(pose.base, 1, 2, 3);
    Check(IsEqual(pose.theta, 0), "SetOrigin cambio la orientacion");
    CheckPoint(spatial.GetPositions3D()[3], 7, 2, 3);

    spatial.SetOrientation(PI / 2);
    pose = spatial.GetPose();
    CheckPoint(pose.base, 1, 2, 3);
    Check(IsEqual(pose.theta, PI / 2), "SetOrientation no actualizo theta");
    CheckPoint(spatial.GetPositions3D()[3], 1, 8, 3);

    spatial.SetPose(pose3d({-2, 4, 1}, -PI / 2));
    pose = spatial.GetPose();
    CheckPoint(pose.base, -2, 4, 1);
    Check(IsEqual(pose.theta, -PI / 2), "SetPose no actualizo theta");
    auto pos = spatial.GetPositions3D();
    CheckPoint(pos[0], -2, 4, 1);
    CheckPoint(pos[3], -2, -2, 1);

    auto after = spatial.GetPositions2D();
    for (std::size_t i = 0; i < before.size(); ++i) {
        CheckPoint(after[i], before[i].x, before[i].y);
    }
}

// 8. SetAngle delega en Finger y actualiza la geometría espacial.
void TestSetAngle() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    SpatialFinger<3> spatial(finger, pose3d({1, 2, 3}, PI / 2), WIDE_ORIENTATION);
    spatial.SetAngle(1, PI / 2);

    // Utilizamos Finger como referencia para comprobar la delegación.
    finger.SetAngle(1, PI / 2);
    auto expected = finger.GetPos();
    auto local = spatial.GetPositions2D();
    auto global = spatial.GetPositions3D();

    for (std::size_t i = 0; i < local.size(); ++i) {
        CheckPoint(local[i], expected[i].x, expected[i].y);
        CheckPoint(global[i], 1, 2 + expected[i].x, 3 + expected[i].y);
    }

    auto pose = spatial.GetPose();
    CheckPoint(pose.base, 1, 2, 3);
    Check(IsEqual(pose.theta, PI / 2), "SetAngle modifico la pose");
}

// 9. SpatialFinger almacena sus propias copias de Finger y pose3d.
void TestCompositionByValue() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    pose3d pose({0, 0, 0}, 0);
    SpatialFinger<3> spatial(finger, pose, WIDE_ORIENTATION);

    finger.SetAngle(1, PI / 2);
    pose.base = {10, 20, 30};
    pose.theta = PI;

    CheckPoint(spatial.GetPositions3D()[3], 6, 0, 0);
    CheckPoint(spatial.GetPose().base, 0, 0, 0);
    Check(IsEqual(spatial.GetPose().theta, 0), "La pose no es independiente");

    auto original = finger.GetPos();
    spatial.SetAngle(1, PI / 4);
    Check(IsEqual(spatial.GetAngles()[1], PI / 4),
          "La copia espacial no actualizo su angulo");
    auto after = finger.GetPos();
    for (std::size_t i = 0; i < original.size(); ++i) {
        CheckPoint(after[i], original[i].x, original[i].y);
    }
}

// 10. La plantilla funciona con un dedo de dos segmentos (pulgar).
void TestFinger2() {
    Finger<2> finger({2, 1}, {0, PI / 2}, {FLEX, FLEX});
    SpatialFinger<2> spatial(finger, pose3d({1, 2, 3}, PI / 2), WIDE_ORIENTATION);
    auto pos = spatial.GetPositions3D();

    Check(pos.size() == 3, "Un dedo de dos segmentos debe tener tres puntos");
    CheckPoint(pos[0], 1, 2, 3);
    CheckPoint(pos[1], 1, 4, 3);
    CheckPoint(pos[2], 1, 4, 4);
}

// 11. Los límites relativos se desplazan con la orientación inicial.
// theta0 = 180 grados; intervalo permitido = [150, 210] grados.
void TestRelativeOrientationLimits() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    const double theta0 = PI;
    SpatialFinger<3> spatial(finger, pose3d({0, 0, 0}, theta0),
                             AngularLimits(-PI / 6, PI / 6));

    Check(IsEqual(spatial.GetInitAngle(), theta0),
          "Orientacion inicial incorrecta");
    Check(IsEqual(spatial.GetPose().theta, theta0),
          "La pose no inicia en la orientacion natural");

    // Un valor interior no debe ser modificado.
    spatial.SetOrientation(theta0 + PI / 12);
    Check(IsEqual(spatial.GetPose().theta, theta0 + PI / 12),
          "Se modifico una orientacion valida");

    // Saturación en ambos extremos, sin normalizar el ángulo a [-pi, pi].
    spatial.SetOrientation(0.0);
    Check(IsEqual(spatial.GetPose().theta, 5 * PI / 6),
          "No se respeto el limite inferior relativo");
    CheckPoint(spatial.GetPositions3D()[3], -3 * std::sqrt(3.0), 3, 0);

    spatial.SetOrientation(2 * PI);
    Check(IsEqual(spatial.GetPose().theta, 7 * PI / 6),
          "No se respeto el limite superior relativo");
    CheckPoint(spatial.GetPositions3D()[3], -3 * std::sqrt(3.0), -3, 0);

    // Los extremos del intervalo también son configuraciones válidas.
    spatial.SetOrientation(5 * PI / 6);
    Check(IsEqual(spatial.GetPose().theta, 5 * PI / 6),
          "El extremo inferior no se conservo");
    spatial.SetOrientation(7 * PI / 6);
    Check(IsEqual(spatial.GetPose().theta, 7 * PI / 6),
          "El extremo superior no se conservo");
}

// 12. Los límites pueden ser asimétricos y la referencia debe permanecer fija.
void TestAsymmetricLimitsAndReset() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    const double theta0 = -PI / 3;
    const double lower = -PI / 12;
    const double upper = PI / 4;
    SpatialFinger<3> spatial(finger, pose3d({1, 2, 3}, theta0),
                             AngularLimits(lower, upper));

    // Repetir las peticiones no debe desplazar el intervalo.
    for (int i = 0; i < 10; ++i) {
        spatial.SetOrientation(theta0 + PI);
        Check(IsEqual(spatial.GetPose().theta, theta0 + upper),
              "El limite superior cambio durante el movimiento");
        spatial.SetOrientation(theta0 - PI);
        Check(IsEqual(spatial.GetPose().theta, theta0 + lower),
              "El limite inferior cambio durante el movimiento");
    }

    spatial.SetOrigin({4, 5, 6});
    spatial.SetAngle(1, PI / 4);
    Check(IsEqual(spatial.GetInitAngle(), theta0),
          "Se modifico la orientacion inicial");

    spatial.SetOrientation(spatial.GetInitAngle());
    Check(IsEqual(spatial.GetPose().theta, theta0),
          "No se pudo restablecer la orientacion inicial");
    CheckPoint(spatial.GetPositions3D()[0], 4, 5, 6);
    Check(IsEqual(spatial.GetAngles()[1], PI / 4),
          "Restablecer la orientacion modifico la flexion");
}

// 13. Un dedo con intervalo [0, 0] no puede rotar lateralmente.
void TestFixedOrientation() {
    Finger<2> finger({2, 1}, {0, 0}, {FLEX, FLEX});
    const double theta0 = PI / 4;
    SpatialFinger<2> spatial(finger, pose3d({0, 0, 0}, theta0),
                             AngularLimits(0.0, 0.0));

    for (double theta : {-PI, 0.0, PI, 2 * PI}) {
        spatial.SetOrientation(theta);
        Check(IsEqual(spatial.GetPose().theta, theta0),
              "Un dedo con orientacion fija pudo rotar");
    }
    CheckPoint(spatial.GetPositions3D()[2],
               3 / std::sqrt(2.0), 3 / std::sqrt(2.0), 0);
}

// 14. SetPose debe respetar los límites y no redefinir la orientación natural.
// Contrato esperado: saturar theta como SetOrientation y actualizar la base.
void TestSetPoseRespectsLimits() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    const double theta0 = PI / 2;
    SpatialFinger<3> spatial(finger, pose3d({0, 0, 0}, theta0),
                             AngularLimits(-PI / 6, PI / 6));

    spatial.SetPose(pose3d({1, 2, 3}, theta0 + PI / 12));
    CheckPoint(spatial.GetPose().base, 1, 2, 3);
    Check(IsEqual(spatial.GetPose().theta, theta0 + PI / 12),
          "SetPose modifico una orientacion valida");
    Check(IsEqual(spatial.GetInitAngle(), theta0),
          "SetPose redefinio la orientacion inicial");

    spatial.SetPose(pose3d({4, 5, 6}, PI));
    CheckPoint(spatial.GetPositions3D()[0], 4, 5, 6);
    Check(IsEqual(spatial.GetPose().theta, 2 * PI / 3),
          "SetPose permitio superar el limite superior");

    spatial.SetPose(pose3d({-1, -2, -3}, -PI));
    CheckPoint(spatial.GetPositions3D()[0], -1, -2, -3);
    Check(IsEqual(spatial.GetPose().theta, PI / 3),
          "SetPose permitio superar el limite inferior");
    Check(IsEqual(spatial.GetInitAngle(), theta0),
          "SetPose cambio la referencia angular");

    spatial.SetOrientation(spatial.GetInitAngle());
    Check(IsEqual(spatial.GetPose().theta, theta0),
          "No se recupero la orientacion natural despues de SetPose");
}

// 15. La flexión conserva sus propios límites, independientes de theta.
void TestJointLimitsDelegation() {
    const AngularLimits limit0(0.0, PI / 4);
    const AngularLimits limit1(0.0, PI / 2);
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {limit0, limit1, FLEX});
    const double theta0 = PI / 3;
    SpatialFinger<3> spatial(finger, pose3d({1, 2, 3}, theta0),
                             AngularLimits(-PI / 6, PI / 6));

    spatial.SetAngle(0, PI);
    spatial.SetAngle(1, PI);
    spatial.SetAngle(2, -PI / 2);
    auto angles = spatial.GetAngles();
    Check(IsEqual(angles[0], PI / 4), "Limite de flexion 0 incorrecto");
    Check(IsEqual(angles[1], PI / 2), "Limite de flexion 1 incorrecto");
    Check(IsEqual(angles[2], 0), "Limite inferior de flexion incorrecto");
    Check(IsEqual(spatial.GetPose().theta, theta0),
          "La flexion modifico la orientacion espacial");

    spatial.SetOrientation(2 * PI);
    auto after = spatial.GetAngles();
    for (std::size_t i = 0; i < angles.size(); ++i) {
        Check(IsEqual(after[i], angles[i]),
              "La rotacion espacial modifico la flexion");
    }
}

// 16. Los límites invertidos deben rechazarse antes de usar std::clamp.
void TestInvalidOrientationLimits() {
    Finger<3> finger({3, 2, 1}, {0, 0, 0}, {FLEX, FLEX, FLEX});
    bool rejected = false;
    try {
        AngularLimits invalid(PI / 6, -PI / 6);
        SpatialFinger<3> spatial(finger, pose3d({0, 0, 0}, 0.0), invalid);
        (void)spatial;
    } catch (const std::exception&) {
        rejected = true;
    }
    Check(rejected, "Se aceptaron limites de orientacion invertidos");
}

} // namespace

int main() {
    struct TestCase {
        const char* name;
        void (*run)();
    };

    const TestCase tests[] = {
        {"Identity", TestIdentity},
        {"Translation", TestTranslation},
        {"Rotation", TestRotation},
        {"Bent finger", TestBentFinger},
        {"Spatial anchor", TestSpatialAnchor},
        {"Length preservation", TestLengthPreservation},
        {"Pose setters", TestPoseSetters},
        {"SetAngle", TestSetAngle},
        {"Composition by value", TestCompositionByValue},
        {"Two-segment finger", TestFinger2},
        {"Relative orientation limits", TestRelativeOrientationLimits},
        {"Asymmetric limits and reset", TestAsymmetricLimitsAndReset},
        {"Fixed orientation", TestFixedOrientation},
        {"SetPose respects limits", TestSetPoseRespectsLimits},
        {"Joint limits delegation", TestJointLimitsDelegation},
        {"Invalid orientation limits", TestInvalidOrientationLimits}
    };

    int failures = 0;
    for (const auto& test : tests) {
        try {
            test.run();
            std::cout << "[PASS] " << test.name << '\n';
        } catch (const std::exception& e) {
            ++failures;
            std::cerr << "[FAIL] " << test.name << ": " << e.what() << '\n';
        }
    }

    if (failures == 0) {
        std::cout << "All SpatialFinger tests passed.\n";
        return 0;
    }

    std::cerr << failures << " SpatialFinger test(s) failed.\n";
    return 1;
}
