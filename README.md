<div align="center">

# 🦾 Robotic Hand Simulator

**Simulador interactivo de una mano robótica mediante cinemática directa, métodos numéricos y visualización 3D.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![raylib](https://img.shields.io/badge/Graphics-raylib-black?logo=raylib)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake)
![Linux](https://img.shields.io/badge/Platform-Linux-FCC624?logo=linux&logoColor=black)
![Status](https://img.shields.io/badge/Status-En%20desarrollo-orange)

Proyecto final de Programación · CIMAT

[Descripción](#descripción) · [Demostraciones](#demostraciones) · [Fundamentos matemáticos](#fundamentos-matemáticos) · [Arquitectura](#arquitectura) · [Instalación](#instalación-y-ejecución) · [Controles](#controles) · [Pruebas](#pruebas-unitarias)

</div>

---

## Descripción

**Robotic Hand Simulator** es un proyecto desarrollado en C++ cuyo objetivo es modelar y visualizar el movimiento de una mano robótica articulada. Combina programación orientada a objetos, programación genérica, cinemática directa, métodos numéricos y computación gráfica mediante raylib.

Actualmente cuenta con dos demostraciones interactivas: un dedo planar en 2D y un dedo espacial en 3D. El modelo tridimensional reutiliza la cinemática planar mediante una transformación rígida que permite orientar el plano de flexión alrededor del eje Z y ubicar su base en el espacio. Cada articulación y la orientación lateral tienen límites configurables.

El objetivo final es integrar cinco dedos en una mano y generar movimientos coordinados mediante interpolación con splines cúbicos. La mano completa, las trayectorias automáticas y la detección de colisiones todavía no forman parte del modelo implementado.

## Demostraciones

<div align="center">
  <img src="assets/images/spatial_finger_demo.webp" width="700" alt="Simulación tridimensional de un dedo articulado con cuadrícula XY, ejes coordenados y controles de teclado">
  <p><em>Demo 3D — Flexión articular y orientación lateral del dedo en el espacio.</em></p>
</div>

<div align="center">
  <img src="assets/images/finger_demo.webp" width="850" alt="Simulación bidimensional de un dedo de tres falanges con cuadrícula y ángulos articulares">
  <p><em>Demo 2D — Cinemática directa planar y visualización de los ángulos articulares.</em></p>
</div>

## Características

- Clases genéricas `Finger<n>` y `SpatialFinger<n>`, con número de falanges definido en tiempo de compilación.
- Cinemática directa planar y transformación rígida al espacio tridimensional mediante composición.
- Longitudes, ángulos, posición de la base y límites articulares personalizables.
- Restricciones de orientación lateral relativas a la orientación inicial de cada dedo.
- Validación de intervalos angulares y saturación mediante `std::clamp()`.
- Visualización interactiva 2D y 3D con raylib, ejes coordenados y cuadrícula XY.
- Renderizado 3D proporcional a las dimensiones del dedo, con grosor, colores y estrechamiento configurables.
- Control manual mediante el teclado e integración temporal independiente de la tasa de fotogramas.
- Herramientas geométricas y de renderizado reutilizables; pruebas unitarias independientes de la interfaz gráfica.

## Fundamentos matemáticos

### Cinemática directa planar

Cada dedo se representa como una cadena cinemática de $n$ segmentos rígidos, con longitudes $L_i$ y ángulos articulares relativos $\theta_i$, para $i=0,\ldots,n-1$.

La orientación absoluta del segmento $i$ es:

$$
\alpha_i = \sum_{j=0}^{i}\theta_j.
$$

A partir de la posición de la base $p_0=(x_0,y_0)$, se calculan recursivamente las posiciones $p_i=(x_i,y_i)$:

$$
x_{i+1}=x_i+L_i\cos(\alpha_i),\qquad
y_{i+1}=y_i+L_i\sin(\alpha_i).
$$

Acumulando el ángulo durante el recorrido, el algoritmo tiene complejidad temporal $O(n)$ y memoria auxiliar $O(1)$, sin contar los arreglos que almacenan el modelo.

### De la cinemática planar al espacio 3D

En lugar de implementar una cadena cinemática espacial general, `SpatialFinger<n>` contiene un `Finger<n>` y transforma sus posiciones planares a un plano vertical orientable. Se utiliza Z como eje vertical y XY como plano de referencia.

Sea $B=(b_x,b_y,b_z)$ la base espacial y $\phi$ la orientación del plano de flexión alrededor de Z (el atributo `theta` de la pose). Definimos las coordenadas locales respecto a la base planar:

$$
u_i=x_i-x_0,\qquad v_i=y_i-y_0.
$$

La posición tridimensional de cada articulación o extremo se obtiene mediante:

$$
P_i=B+\begin{pmatrix}
u_i\cos\phi\\
u_i\sin\phi\\
v_i
\end{pmatrix}.
$$

Equivalentemente, esta transformación consiste en insertar la cadena planar en el plano XZ, aplicar una rotación $R_z(\phi)$ y trasladarla a $B$:

$$
R_z(\phi)=\begin{pmatrix}
\cos\phi&-\sin\phi&0\\
\sin\phi&\cos\phi&0\\
0&0&1
\end{pmatrix}.
$$

Como la transformación preserva distancias, las longitudes de las falanges permanecen invariantes:

$$
\|P_{i+1}-P_i\|_2=\|p_{i+1}-p_i\|_2=L_i.
$$

Con la base fija, un dedo de tres falanges tiene cuatro grados de libertad en este modelo: tres ángulos de flexión y una orientación lateral. Las falanges permanecen en un mismo plano; no se pretende representar todavía una cadena espacial con ejes articulares arbitrarios.

### Restricciones articulares y espaciales

Cada articulación tiene un intervalo de movimiento permitido:

$$
\theta_i^{\min}\leq\theta_i\leq\theta_i^{\max}.
$$

Para la orientación espacial, sea $\phi_0$ la orientación inicial y $\delta_{\min},\delta_{\max}$ los límites relativos. Entonces:

$$
\phi_0+\delta_{\min}\leq\phi\leq\phi_0+\delta_{\max}.
$$

Esta formulación permite asignar distintas orientaciones naturales a los dedos y reutilizar intervalos relativos. Por ejemplo, una orientación inicial de 180° con límites relativos de ±30° permite orientaciones entre 150° y 210°.

`AngularLimits` rechaza intervalos invertidos al construirlos. `SetAngle()` y `SetOrientation()` saturan los ángulos solicitados; internamente se utilizan radianes. Estas restricciones delimitan el espacio de configuraciones, pero no garantizan ausencia de colisiones.

### Control manual e integración temporal

El movimiento de cada articulación se describe mediante una velocidad angular prescrita:

$$
\frac{d\theta_i}{dt}=\omega_i.
$$

La actualización utiliza Euler explícito, tanto para las articulaciones como para la orientación espacial:

$$
\theta_i^{k+1}=\theta_i^k+\omega_i\Delta t_k,\qquad
\phi^{k+1}=\phi^k+\omega_z\Delta t_k.
$$

El intervalo temporal se obtiene mediante `GetFrameTime()`, de modo que la velocidad prescrita no depende directamente de los FPS. Para velocidades constantes durante el intervalo, antes de aplicar los límites, la actualización es exacta en aritmética real.

### Renderizado proporcional

El modelo matemático y su representación gráfica comparten las mismas unidades espaciales. Para que el aspecto del dedo sea independiente de su escala, el renderizado utiliza como referencia la longitud mínima de sus falanges:

$$
L_{\min}=\min_i L_i.
$$

Los radios visuales de las articulaciones y segmentos se calculan mediante coeficientes adimensionales configurables en `FingerStyle`:

$$
r_{\mathrm{art}}=c_{\mathrm{art}}L_{\min},\qquad
r_{\mathrm{seg}}=c_{\mathrm{seg}}L_{\min}.
$$

Opcionalmente se aplica un factor de estrechamiento hacia la punta, $1-\beta i/n$, con $0\leq\beta<1$. Los radios son parámetros de visualización, no dimensiones anatómicas medidas. Raylib representa los puntos mediante esferas y los segmentos mediante cilindros definidos por sus extremos.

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
    A[Control manual] --> C[Restricciones y ángulos articulares]
    B[Trayectorias con splines - planeado] -.-> C
    C --> D[Finger: cinemática planar]
    D --> E[Posiciones 2D]
    E --> F[Demo 2D]
    E --> G[SpatialFinger: transformación rígida]
    A --> H[Orientación espacial restringida]
    H --> G
    G --> I[Posiciones 3D]
    I --> J[FingerRenderer]
    K[FingerStyle] --> J
    J --> L[Demo 3D con raylib]
    M[SceneRenderer] --> L
```

| Componente | Responsabilidad |
|:--|:--|
| `Finger<n>` | Cinemática planar, longitudes y restricciones articulares. |
| `SpatialFinger<n>` | Composición del dedo planar, anclaje y orientación espacial. |
| `point2d`, `point3d`, `pose3d` | Tipos geométricos del modelo. |
| `AngularLimits` | Representación y validación de intervalos angulares. |
| `GeometryUtils` | Operaciones matemáticas reutilizables sin raylib. |
| `RaylibUtils` | Conversión de tipos geométricos a tipos de raylib. |
| `FingerStyle`, `FingerRenderer` | Apariencia y renderizado proporcional de los dedos. |
| `SceneRenderer` | Cámara, cuadrícula y ejes de referencia. |
| `examples/` | Configuración de las demos, entradas de teclado e interfaz. |

### Estructura del proyecto

```text
RoboticHandSimulator/
├── include/
│   ├── geometry/
│   │   ├── Point2D.hpp
│   │   ├── Point3D.hpp
│   │   ├── Pose3D.hpp
│   │   ├── AngularLimits.hpp
│   │   └── GeometryUtils.hpp
│   ├── hand/
│   │   ├── Finger.hpp
│   │   ├── Finger.tpp
│   │   ├── SpatialFinger.hpp
│   │   └── SpatialFinger.tpp
│   └── rendering/
│       ├── RaylibUtils.hpp
│       ├── SceneRenderer.hpp
│       ├── FingerStyle.hpp
│       └── FingerRenderer.hpp
├── src/
│   └── main.cpp
├── examples/
│   ├── finger_demo.cpp
│   └── spatial_finger_demo.cpp
├── tests/
│   ├── test_finger.cpp
│   └── test_spatial_finger.cpp
├── assets/
│   └── images/
│       ├── finger_demo.webp
│       └── spatial_finger_demo.webp
├── CMakeLists.txt
└── README.md
```

### Ejemplo de uso: modelo espacial sin raylib

```cpp
#include "hand/Finger.hpp"
#include "hand/SpatialFinger.hpp"

int main(){
    constexpr double pi = 3.14159265358979323846;

    AngularLimits flexion(0.0, pi);

    Finger<3> finger(
        {4.0, 2.2, 1.8},
        {0.0, 0.0, 0.0},
        {flexion, flexion, flexion}
    );

    pose3d pose({0, 0, 0}, pi);
    AngularLimits orientation(-pi/6, pi/6);

    SpatialFinger<3> spatial(finger, pose, orientation);

    spatial.SetAngle(1, pi/4);
    spatial.SetOrientation(pi + pi/12);

    auto positions2D = spatial.GetPositions2D();
    auto positions3D = spatial.GetPositions3D();

    return 0;
}
```

Para visualizar el mismo modelo con raylib se puede reutilizar `DrawFinger(spatial, style)` dentro de un bloque `BeginMode3D(camera)` / `EndMode3D()`.

## Instalación y ejecución

### Requisitos

- Compilador compatible con C++17 (GCC o Clang).
- CMake y Git.
- raylib y las dependencias gráficas requeridas por la configuración del proyecto.

El entorno de desarrollo actual es Linux (Pop!_OS).

Desde la raíz del repositorio:

```bash
cmake -S . -B build
cmake --build build
```

**Demo planar (2D):**

```bash
./build/finger_demo
```

**Demo espacial (3D):**

```bash
./build/spatial_finger_demo
```

Después de modificar el código, basta con recompilar el target correspondiente, por ejemplo:

```bash
cmake --build build --target spatial_finger_demo
./build/spatial_finger_demo
```

## Controles

### Demo 2D

| Articulación | Incrementar ángulo | Disminuir ángulo |
|:--|:--:|:--:|
| 0 — Proximal | `Q` | `A` |
| 1 — Intermedia | `W` | `S` |
| 2 — Distal | `E` | `D` |

Los ángulos se muestran en grados para facilitar su interpretación.

### Demo 3D

| Tecla | Acción |
|:--|:--|
| `1`, `2`, `3` | Seleccionar articulación. |
| `↑` / `↓` | Incrementar / disminuir su ángulo de flexión. |
| `→` / `←` | Incrementar / disminuir la orientación del plano alrededor de Z. |
| `R` | Restablecer las articulaciones a cero y recuperar la orientación inicial. |

En ambas demos, `ESC` cierra la ventana y se muestran los FPS.

## Pruebas unitarias

El modelo matemático se prueba sin inicializar raylib. CTest reúne las pruebas de `Finger` y `SpatialFinger`.

```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

También se pueden ejecutar por separado:

```bash
cmake --build build --target test_finger test_spatial_finger
./build/test_finger
./build/test_spatial_finger
```

| Batería | Cobertura |
|:--|:--|
| `FingerTest` | Cinemática directa, desplazamiento de la base, getters, constructores, índices inválidos, saturación, articulaciones fijas y parámetros inválidos. |
| `SpatialFingerTests` | 16 casos: identidad, traslación, rotación, flexión, anclaje espacial, conservación de longitudes, setters, composición por valor, dedos de dos segmentos y restricciones articulares y espaciales. |

Las comprobaciones de `SpatialFinger` utilizan una tolerancia numérica y lanzan excepciones ante fallos, incluso en modo Release. Para las pruebas que emplean `assert()`, compilar con las aserciones habilitadas (sin `NDEBUG`).

## Plan de desarrollo

- [x] Modelo genérico de un dedo y cinemática directa planar.
- [x] Visualización interactiva 2D.
- [x] Control manual e integración temporal.
- [x] Restricciones articulares y validación de parámetros.
- [x] Tipos geométricos y transformación espacial del dedo.
- [x] Restricciones de orientación relativas a la configuración inicial.
- [x] Visualización interactiva 3D con raylib.
- [x] Renderizado proporcional y herramientas gráficas reutilizables.
- [x] Pruebas unitarias de los modelos planar y espacial.
- [ ] Clase `Hand` e integración de cinco dedos con una palma.
- [ ] Visualización y control de la mano completa.
- [ ] Interpolación mediante splines cúbicos y control automático de trayectorias.
- [ ] Incorporación de modelos CAD de piezas articuladas (extensión propuesta).

## Tecnologías

| Tecnología | Uso |
|:--|:--|
| C++17 | Modelo matemático, clases, composición y plantillas |
| STL | Arreglos, algoritmos y manejo de excepciones |
| raylib | Visualización 2D/3D y manejo de entradas |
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
