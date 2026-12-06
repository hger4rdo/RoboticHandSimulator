<div align="center">

# 🦾 Robotic Hand Simulator

**Simulador interactivo de una mano robótica mediante cinemática directa y métodos numéricos.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![raylib](https://img.shields.io/badge/Graphics-raylib-black?logo=raylib)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake)
![Linux](https://img.shields.io/badge/Platform-Linux-FCC624?logo=linux&logoColor=black)
![Status](https://img.shields.io/badge/Status-En%20desarrollo-orange)

Proyecto final de Programación · CIMAT

[Descripción](#descripción) · [Fundamentos matemáticos](#fundamentos-matemáticos) · [Instalación](#instalación-y-ejecución) · [Controles](#controles) · [Pruebas](#pruebas-unitarias)

</div>

---

## Descripción

**Robotic Hand Simulator** es un proyecto desarrollado en C++ cuyo objetivo es modelar y visualizar el movimiento de una mano robótica articulada. Combina programación orientada a objetos, programación genérica, cinemática directa, métodos numéricos y computación gráfica mediante raylib.

Actualmente cuenta con un prototipo interactivo bidimensional de un dedo con un número configurable de falanges. El usuario puede controlar las articulaciones mediante el teclado, respetando sus restricciones angulares y manteniendo una velocidad independiente de la tasa de fotogramas.

El objetivo final es integrar cinco dedos en un entorno tridimensional y generar movimientos coordinados mediante interpolación con splines cúbicos.

<!-- Agregar una captura del demo cuando esté disponible:
<div align="center">
  <img src="assets/images/finger_demo.png" width="800" alt="Demo interactivo del dedo robótico">
</div>
-->

## Características

- Clase genérica `Finger<n>` con número de segmentos definido en tiempo de compilación.
- Cinemática directa para cadenas de segmentos rígidos en el plano.
- Longitudes, ángulos iniciales, base y límites articulares personalizables.
- Validación de parámetros y saturación angular.
- Visualización interactiva 2D con raylib.
- Control manual de las articulaciones mediante el teclado.
- Movimiento independiente de los FPS.
- Visualización de los ángulos actuales y los FPS.
- Pruebas unitarias independientes de la interfaz gráfica.

## Fundamentos matemáticos

### Cinemática directa

Cada dedo se representa como una cadena cinemática planar de $n$ segmentos rígidos, con longitudes $L_i$ y ángulos relativos $\theta_i$.

La orientación absoluta del segmento $i$ es:

$$
\alpha_i = \sum_{j=0}^{i}\theta_j.
$$

A partir de la posición de la base $P_0=(x_0,y_0)$, calculamos recursivamente las posiciones:

$$
x_{i+1}=x_i+L_i\cos(\alpha_i),\qquad
y_{i+1}=y_i+L_i\sin(\alpha_i).
$$

El algoritmo tiene complejidad temporal $O(n)$ y memoria auxiliar $O(1)$, sin contar los arreglos que almacenan el modelo.

### Control manual e integración temporal

El movimiento de cada articulación se describe mediante una velocidad angular prescrita:

$$
\frac{d\theta_i}{dt}=\omega_i.
$$

La actualización utiliza el método de Euler explícito:

$$
\theta_i^{k+1}=\theta_i^k+\omega_i\Delta t_k.
$$

El intervalo temporal se obtiene mediante `GetFrameTime()`, evitando que la velocidad de movimiento dependa de los FPS. Para una velocidad constante durante el intervalo, esta actualización es exacta en aritmética real.

### Restricciones articulares

Cada articulación tiene un intervalo de movimiento permitido:

$$
\theta_i^{\min}\leq\theta_i\leq\theta_i^{\max}.
$$

Los constructores validan los parámetros y `SetAngle()` utiliza `std::clamp()` para saturar los ángulos solicitados. Internamente todos los ángulos se expresan en radianes.

### Generación de trayectorias (planeada)

Para los movimientos automáticos se propone utilizar splines cúbicos que interpolen configuraciones articulares conocidas en diferentes instantes:

$$
\theta_i(t)=S_i(t).
$$

La continuidad de las primeras dos derivadas del spline permite planificar trayectorias con velocidad y aceleración angular continuas entre tramos. Se deberán verificar los límites articulares también entre nodos y establecer condiciones de frontera adecuadas.

## Arquitectura

El modelo matemático es independiente de raylib. Esto permite probar la cinemática sin abrir una ventana y sustituir la representación gráfica sin modificar el modelo.

```mermaid
flowchart TD
    A[Control manual] --> C[Finger::SetAngle]
    B[Trayectorias con splines - planeado] -.-> C
    C --> D[Restricciones articulares]
    D --> E[ForwardKinematics]
    E --> F[Posiciones de las articulaciones]
    F --> G[Visualización 2D con raylib]
    F -.-> H[Visualización 3D - planeada]
```

### Estructura del proyecto

```text
RoboticHandSimulator/
├── include/
│   └── hand/
│       ├── Finger.hpp       # Declaración del modelo
│       └── Finger.tpp       # Implementación de la plantilla
├── src/
│   └── main.cpp             # Aplicación principal
├── examples/
│   └── finger_demo.cpp      # Demo interactivo 2D
├── tests/
│   └── test_finger.cpp      # Pruebas unitarias
├── CMakeLists.txt          # Configuración de compilación
└── README.md
```

### Ejemplo de uso

```cpp
#include "hand/Finger.hpp"

int main(){
    //Inicializamos un dedo de tres falanges
    Finger<3> f({4,2.2,1.8}, {0,0,0}, {0,0});

    //Modificamos el angulo de la segunda articulacion
    f.SetAngle(1, FINGER_PI/4.0);

    //Obtenemos las posiciones mediante cinematica directa
    auto positions = f.GetPos();

    return 0;
}
```

## Instalación y ejecución

### Requisitos

- Compilador compatible con C++17 (GCC o Clang).
- CMake y Git.
- raylib y las dependencias gráficas requeridas por la configuración del proyecto.

El entorno de desarrollo actual es Linux (Pop!_OS).

Desde la carpeta raíz del repositorio, configuramos y compilamos el proyecto:

```bash
cmake -S . -B build
cmake --build build
```

Para ejecutar el demo interactivo:

```bash
./build/finger_demo
```

Después de modificar el código, no es necesario volver a configurar CMake en cada ocasión:

```bash
cmake --build build --target finger_demo
./build/finger_demo
```

## Controles

| Articulación | Incrementar ángulo | Disminuir ángulo |
|:--|:--:|:--:|
| 0 — Proximal | `Q` | `A` |
| 1 — Intermedia | `W` | `S` |
| 2 — Distal | `E` | `D` |

Presiona `ESC` para cerrar la ventana. Los ángulos se muestran en grados para facilitar su interpretación.

## Pruebas unitarias

Las pruebas verifican el modelo matemático de manera independiente de raylib mediante `assert()`.

```bash
cmake --build build --target test_finger
./build/test_finger
```

También pueden ejecutarse mediante CTest:

```bash
ctest --test-dir build --output-on-failure
```

La batería de pruebas cubre la cinemática directa, dedos con distinto número de segmentos, desplazamiento de la base, getters, constructores, índices inválidos, saturación angular, restricciones personalizadas, articulaciones fijas y parámetros inválidos.

> Compilar las pruebas con las aserciones activadas (sin `NDEBUG`).

## Plan de desarrollo

- [x] Modelo genérico de un dedo y cinemática directa.
- [x] Visualización interactiva 2D.
- [x] Control manual e integración temporal.
- [x] Restricciones articulares y validación de parámetros.
- [x] Visualización de ángulos y FPS.
- [ ] Verificación de la batería ampliada de pruebas unitarias.
- [ ] Interpolación mediante splines cúbicos.
- [ ] Control automático de trayectorias.
- [ ] Clase `Hand` e integración de cinco dedos.
- [ ] Visualización tridimensional con raylib.
- [ ] Incorporación de modelos CAD de piezas articuladas (extensión propuesta).

## Tecnologías

| Tecnología | Uso |
|:--|:--|
| C++17 | Modelo matemático, clases y plantillas |
| STL | Arreglos, algoritmos y manejo de excepciones |
| raylib | Visualización y manejo de entradas |
| CMake / CTest | Compilación y pruebas |
| Git / GitHub | Control de versiones |

## Autor

**Gerardo Martínez Fuentes**
Centro de Investigación en Matemáticas (CIMAT)
Proyecto final de Programación

---

<div align="center">

*De las ecuaciones matemáticas al movimiento de una mano robótica.*

</div>
