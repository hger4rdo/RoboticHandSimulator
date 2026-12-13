<div align="center">

# 🦾 Robotic Hand Simulator

**Simulador interactivo de una mano robótica mediante cinemática directa, splines cúbicos y visualización 3D en tiempo real.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![raylib](https://img.shields.io/badge/Graphics-raylib%205.5-black?logo=raylib)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake)
![Linux](https://img.shields.io/badge/Platform-Linux-FCC624?logo=linux&logoColor=black)
![Windows](https://img.shields.io/badge/Platform-Windows-0078D4?logo=windows&logoColor=white)
[![Release](https://img.shields.io/github/v/release/hger4rdo/RoboticHandSimulator?label=Release)](https://github.com/hger4rdo/RoboticHandSimulator/releases/latest)

Proyecto final de Programación · CIMAT

[![Descargar para Linux](https://img.shields.io/badge/Descargar-Linux%20x86__64-FCC624?style=for-the-badge&logo=linux&logoColor=black)](https://github.com/hger4rdo/RoboticHandSimulator/releases/download/v1.0.0/RoboticHandSimulator-v1.0.0-linux-x86_64.tar.gz)
[![Descargar para Windows](https://img.shields.io/badge/Descargar-Windows%20x86__64-0078D4?style=for-the-badge&logo=windows&logoColor=white)](https://github.com/hger4rdo/RoboticHandSimulator/releases/download/v1.0.0/RoboticHandSimulator-v1.0.0-windows-x86_64.zip)

**Ejecutables precompilados · No es necesario compilar el proyecto.**

[Descripción](#descripción) · [Descargas](#descargas) · [Demostraciones](#demostraciones) · [Fundamentos matemáticos](#fundamentos-matemáticos) · [Arquitectura](#arquitectura) · [Instalación](#instalación-y-ejecución) · [Controles](#controles) · [Pruebas](#pruebas-unitarias)

</div>

---

## Descripción

**Robotic Hand Simulator** es un simulador cinemático desarrollado en C++17 como proyecto final de Programación en el CIMAT. Integra programación genérica y orientada a objetos, métodos numéricos y computación gráfica para modelar una mano robótica de cinco dedos.

La aplicación principal permite manipular las articulaciones y orientaciones de los dedos, cambiar la perspectiva de la cámara y reproducir movimientos coordinados. La biblioteca `CubicSpline`, implementada en C++, genera transiciones articulares a partir de la configuración actual y una pose objetivo, con velocidades inicial y final prescritas.

El proyecto también conserva las demostraciones individuales en 2D y 3D, y separa las bibliotecas de cinemática e interpolación de la visualización con raylib.

## Descargas

La primera versión estable, **v1.0.0**, está disponible en [GitHub Releases](https://github.com/hger4rdo/RoboticHandSimulator/releases/tag/v1.0.0). Se distribuyen ejecutables de 64 bits para Linux y Windows, generados a partir de la misma base de código C++.

| Plataforma | Paquete | Tamaño aproximado |
|:--|:--|--:|
| Linux x86-64 | [Descargar `.tar.gz`](https://github.com/hger4rdo/RoboticHandSimulator/releases/download/v1.0.0/RoboticHandSimulator-v1.0.0-linux-x86_64.tar.gz) | 699 KB |
| Windows x86-64 | [Descargar `.zip`](https://github.com/hger4rdo/RoboticHandSimulator/releases/download/v1.0.0/RoboticHandSimulator-v1.0.0-windows-x86_64.zip) | 750 KB |

### Linux

Descarga el paquete y, desde el directorio donde se guardó, ejecuta:

```bash
tar -xzf RoboticHandSimulator-v1.0.0-linux-x86_64.tar.gz
cd RoboticHandSimulator-v1.0.0-linux-x86_64
./robotic_hand
```

Si el archivo perdió el permiso de ejecución, utiliza `chmod +x robotic_hand` antes de iniciarlo.

**Requisitos del binario v1.0.0:** Linux x86-64 con glibc 2.38 o superior, una biblioteca libstdc++ que proporcione `GLIBCXX_3.4.29` y `CXXABI_1.3.9`, y un entorno gráfico compatible con X11 (o XWayland) y OpenGL 3.3. Ubuntu 24.04 LTS es un ejemplo de distribución con una versión de glibc suficiente; Ubuntu 22.04 LTS y Debian 12 no satisfacen este requisito del binario actual. La compatibilidad gráfica depende del sistema y sus controladores.

Para consultar la versión de glibc instalada:

```bash
getconf GNU_LIBC_VERSION
```

### Windows

1. Descarga el archivo `.zip` y extrae su contenido.
2. Abre la carpeta `RoboticHandSimulator-v1.0.0-windows-x86_64`.
3. Ejecuta `robotic_hand.exe` con doble clic.

Se requiere Windows de 64 bits (x86-64) y un controlador gráfico compatible con OpenGL 3.3. El ejecutable se generó mediante compilación cruzada con MinGW-w64 desde Linux y se comprobó su funcionamiento en una computadora con Windows. Puede aparecer una consola adicional junto a la ventana gráfica, ya que el binario utiliza el subsistema de consola.

### Notas de distribución

- raylib y las bibliotecas propias de cinemática e interpolación están enlazadas estáticamente; no es necesario instalar raylib, CMake ni un compilador para utilizar los paquetes precompilados.
- En Linux permanecen dependencias dinámicas del sistema. En Windows, las importaciones directas de DLL corresponden a bibliotecas del sistema operativo; no se requieren DLL adicionales de MinGW ni de raylib.
- Si tu distribución Linux no cumple los requisitos del binario, puedes [compilar desde el código fuente](#instalación-y-ejecución).
- Los paquetes incluyen la aplicación principal; las demostraciones independientes se pueden generar compilando el repositorio.

## Demostraciones


### Mano robótica — trayectorias automáticas

<div align="center">
  <img src="assets/gifs/indexFLexion.gif" width="720" alt="Animación de flexión del dedo índice mediante splines cúbicos">
  <p><strong>Flexión del índice</strong> — Flexión predominante del índice, acompañada por el medio y el anular.</p>
</div>

<table>
  <tr>
    <td align="center" width="50%">
      <img src="assets/gifs/palmar.gif" width="100%" alt="Animación de cierre palmar de la mano robótica">
      <p><strong>Cierre palmar</strong></p>
      <p>Flexión coordinada de los dedos.</p>
    </td>
    <td align="center" width="50%">
      <img src="assets/gifs/pinch.gif" width="100%" alt="Animación del gesto de pinza de la mano robótica">
      <p><strong>Pinza (pinch)</strong></p>
      <p>Aproximación cinemática de una pinza pulgar–índice.</p>
    </td>
  </tr>
</table>

Los GIF se obtienen de la visualización del simulador y muestran ejemplos de trayectorias articulares, no una simulación de fuerzas de agarre.

### Demostraciones individuales — 2D y 3D

<div align="center">
  <img src="assets/images/spatial_finger_demo.png" width="700" alt="Simulación tridimensional de un dedo articulado con cuadrícula XY, ejes coordenados y controles de teclado">
  <p><em>Demo 3D — Flexión articular y orientación lateral del dedo en el espacio.</em></p>
</div>

<div align="center">
  <img src="assets/images/finger_demo.png" width="850" alt="Simulación bidimensional de un dedo de tres falanges con cuadrícula y ángulos articulares">
  <p><em>Demo 2D — Cinemática directa planar y visualización de los ángulos articulares.</em></p>
</div>

## Características

- Modelo genérico de dedos mediante `Finger<n>` y `SpatialFinger<n>`; mano de cinco dedos mediante composición por valor.
- Cinemática directa planar y transformación rígida a 3D; longitudes, bases y restricciones angulares configurables.
- Control manual de 14 ángulos de flexión y cinco orientaciones alrededor del eje Z.
- Interpolación cúbica natural y con derivadas prescritas en los extremos, mediante un sistema tridiagonal.
- Animación sincronizada de articulaciones y orientación del pulgar, con transiciones desde la pose actual.
- Cuatro poses predefinidas: mano abierta, flexión del índice, cierre palmar y pinza.
- Visualización de la palma y los dedos, cámaras frontal y lateral, cuadrícula XY, ejes y paneles de información.
- Grabación GIF mediante el atajo indicado en el HUD; demos independientes con capturas PNG.
- Bibliotecas estáticas de cinemática e interpolación, con cuatro baterías de pruebas registradas en CTest.
- Distribución de ejecutables precompilados para Linux y Windows x86-64 mediante GitHub Releases.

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

### Modelo de la mano completa

`Hand` contiene por valor un `SpatialFinger<2>` para el pulgar y cuatro `SpatialFinger<3>` en un diccionario identificado por los nombres `index`, `middle`, `ring` y `pinky`. `CreateDefaultHand()` establece las longitudes, las bases y las orientaciones iniciales.

Con la palma fija, el modelo dispone de 14 coordenadas de flexión y cinco de orientación lateral, es decir, 19 coordenadas articulares en total. La representación de la palma es un prisma rectangular fijo; no es una pieza dinámica. El control automático puede actuar sobre las 14 coordenadas de flexión y la orientación del pulgar, mientras que el control manual permite orientar cada dedo.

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

### Interpolación mediante splines cúbicos

La clase `CubicSpline` interpola datos escalares en nodos estrictamente crecientes $t_0,\ldots,t_{m-1}$, con al menos dos nodos. En cada intervalo se utiliza un polinomio de grado a lo sumo tres:

$$
S_i(t)=a_i+b_i(t-t_i)+c_i(t-t_i)^2+d_i(t-t_i)^3.
$$

Se exige interpolación de los valores nodales y continuidad de $S$, $S'$ y $S''$ en los nodos interiores. La biblioteca admite dos condiciones de frontera:

- **Natural:** $S''(t_0)=S''(t_{m-1})=0$.
- **Derivadas prescritas (clamped):** $S'(t_0)=v_0$ y $S'(t_{m-1})=v_f$, mediante `CubicSpline::EndpointVelocities`.

#### Construcción numérica

Sean $h_i=t_{i+1}-t_i$, $\Delta_i=(y_{i+1}-y_i)/h_i$ y $c_i=S''(t_i)/2$. Los coeficientes interiores satisfacen

$$
h_{i-1}c_{i-1}+2(h_{i-1}+h_i)c_i+h_ic_{i+1}
=3(\Delta_i-\Delta_{i-1}),\qquad i=1,\ldots,m-2.
$$

En el caso natural se añade $c_0=c_{m-1}=0$. Para derivadas prescritas se utilizan

$$
2h_0c_0+h_0c_1=3(\Delta_0-v_0),
$$

$$
h_{m-2}c_{m-2}+2h_{m-2}c_{m-1}=3(v_f-\Delta_{m-2}).
$$

El sistema se resuelve mediante el **algoritmo de Thomas** (eliminación hacia adelante y sustitución hacia atrás), sin formar una matriz densa. Los coeficientes restantes se recuperan como

$$
a_i=y_i,\qquad b_i=\Delta_i-\frac{h_i}{3}(2c_i+c_{i+1}),\qquad
 d_i=\frac{c_{i+1}-c_i}{3h_i}.
$$

La construcción requiere tiempo y memoria $O(m)$. `Evaluate()` localiza el intervalo mediante búsqueda binaria ($O(\log m)$) y evalúa el polinomio por el esquema de Horner. La implementación verifica entradas finitas, orden de los nodos y dominio de evaluación; también comprueba pivotes y coeficientes durante la construcción.

### Generación de trayectorias articulares

`HandPose` describe las flexiones objetivo por dedo y, opcionalmente, la orientación absoluta del pulgar. Los dedos no incluidos en una pose conservan sus flexiones. `HandAnimationController::MoveTo()` construye un spline por cada articulación solicitada y, cuando corresponde, otro para la orientación del pulgar. Todos comparten una duración $T>0$ y un mismo reloj.

Actualmente cada transición utiliza dos nodos, $0$ y $T$, con velocidades nulas en ambos extremos:

$$
q(0)=q_0,\qquad q(T)=q_f,\qquad \dot q(0)=\dot q(T)=0.
$$

La solución cúbica equivalente, con $u=t/T$, es

$$
q(t)=q_0+(q_f-q_0)(3u^2-2u^3),\qquad 0\leq t\leq T.
$$

Por tanto,

$$
\dot q(t)=\frac{q_f-q_0}{T}(6u-6u^2),\qquad
\ddot q(t)=\frac{q_f-q_0}{T^2}(6-12u).
$$

La trayectoria comienza y termina con velocidad cero. Reducir $T$ aumenta las magnitudes de velocidad y aceleración para un mismo desplazamiento. En las cuatro animaciones predefinidas, la interfaz utiliza $T=1.5$ segundos.

En cada fotograma, `Update()` avanza el reloj con el tiempo real transcurrido, lo limita a $T$, evalúa las trayectorias y aplica los ángulos a `Hand`. Los coeficientes se calculan una sola vez al solicitar el movimiento, no en cada fotograma. El primer fotograma utiliza $\Delta t=0$ para reproducir la pose inicial.

Los setters aplican los límites angulares del modelo. Para una transición de dos nodos con velocidades nulas, el perfil es monótono entre extremos; si ambos pertenecen al intervalo permitido, no se produce sobrepaso. Los splines generales con nodos intermedios pueden sobrepasar sus valores nodales y requieren comprobaciones adicionales.

**Alcance:** aunque un spline general es $C^2$ en sus nodos interiores, las transiciones actuales no imponen aceleración nula en los extremos. Al interrumpir una animación con otra se conserva la posición inicial, pero no necesariamente la velocidad anterior. No se garantiza continuidad de aceleración al concatenar movimientos ni se resuelve cinemática inversa, dinámica o contacto físico.

## Arquitectura

La cinemática y la interpolación no dependen de raylib. La aplicación conecta ambas bibliotecas mediante controladores y una capa de visualización.

```mermaid
flowchart TD
    A[Teclado y ratón] --> B[HandView]
    B --> C[HandController: control manual]
    B --> D[HandMotionPresets]
    D --> E[HandAnimationController]
    F[CubicSpline] --> E
    C --> G[Hand]
    E --> G
    H[HandFactory] --> G
    G --> I[SpatialFinger]
    I --> J[Finger: cinemática planar]
    J --> K[Transformación a 3D]
    K --> L[HandRenderer / FingerRenderer]
    G --> M[HandHUD]
    L --> N[Visualización con raylib]
    M --> N
    O[SceneRenderer] --> N
```

| Componente | Responsabilidad |
|:--|:--|
| `Finger<n>` | Cadena cinemática planar y límites de flexión. |
| `SpatialFinger<n>` | Anclaje, orientación y posiciones espaciales. |
| `Hand`, `HandFactory` | Composición de los cinco dedos y configuración por defecto. |
| `CubicSpline` | Construcción y evaluación de interpolantes cúbicos escalares. |
| `HandPose`, `HandMotionPresets` | Configuraciones objetivo y movimientos predefinidos. |
| `HandAnimationController` | Preparación y reproducción de trayectorias; métodos de pausa y reanudación disponibles en su API. |
| `HandController` | Entrada manual del teclado. |
| `HandView`, `HandHUD` | Bucle de actualización, cambio de cámara e interfaz. |
| `HandRenderer`, `FingerRenderer`, `FingerStyle` | Representación de palma y dedos, y estilo visual. |
| `SceneRenderer`, `RaylibUtils` | Escena, cámara y conversión de tipos gráficos. |
| `geometry/` | Tipos geométricos, límites angulares y utilidades. |

### Estructura del proyecto

Árbol resumido de los componentes principales:

```text
RoboticHandSimulator/
├── main.cpp
├── include/
│   ├── hand.hpp
│   ├── geometry/
│   │   ├── Point2D.hpp
│   │   ├── Point3D.hpp
│   │   ├── Pose3D.hpp
│   │   ├── AngularLimits.hpp
│   │   └── Utils.hpp
│   ├── hand/
│   │   ├── Finger.hpp
│   │   ├── Finger.tpp
│   │   ├── SpatialFinger.hpp
│   │   ├── SpatialFinger.tpp
│   │   ├── Hand.hpp
│   │   └── HandFactory.hpp
│   ├── interpolation/
│   │   └── CubicSpline.hpp
│   ├── controllers/
│   │   ├── HandController.hpp
│   │   ├── HandAnimationController.hpp
│   │   └── HandMotionPresets.hpp
│   └── rendering/
│       ├── FingerStyle.hpp
│       ├── FingerRenderer.hpp
│       ├── HandRenderer.hpp
│       ├── HandHUD.hpp
│       ├── HandView.hpp
│       ├── RaylibUtils.hpp
│       └── SceneRenderer.hpp
├── src/
│   ├── Hand.cpp
│   ├── HandFactory.cpp
│   └── interpolation/
│       └── CubicSpline.cpp
├── examples/
│   ├── finger_demo.cpp
│   └── spatial_finger_demo.cpp
├── tests/
│   ├── test_finger.cpp
│   ├── test_spatial_finger.cpp
│   ├── test_hand.cpp
│   └── test_cubic_spline.cpp
├── assets/
│   ├── images/
│   │   ├── finger_demo.png
│   │   └── spatial_finger_demo.png
│   └── gifs/
│       ├── indexFLexion.gif
│       ├── palmar.gif
│       └── pinch.gif
├── CMakeLists.txt
└── README.md
```

### Ejemplo de uso sin raylib

La API permite preparar y evaluar una transición sin abrir una ventana. Por ejemplo, para obtener la configuración a mitad de un movimiento de pinza:

```cpp
#include "hand.hpp"

int main() {
    Hand hand = CreateDefaultHand();
    HandAnimationController animation;

    animation.MoveTo(hand, HandMotionPresets::Pinch(), 1.5);
    animation.Update(hand, 0.75);

    auto positions = hand.GetThumb().GetPositions3D();
    return 0;
}
```

Este ejemplo utiliza las bibliotecas `hand` e `interpolation`, sin enlazar raylib. `MoveTo()` prepara la trayectoria; `Update()` modifica la mano.

## Instalación y ejecución

Esta sección está destinada a quienes desean compilar el código fuente, modificar el simulador o ejecutar las pruebas. Para utilizar la aplicación sin compilar, consulta [Descargas](#descargas).

### Requisitos de compilación

- Compilador compatible con C++17 y compilador C para las dependencias.
- CMake 3.20 o posterior y Git.
- Conexión a Internet durante la primera configuración para obtener raylib 5.5 mediante `FetchContent`.
- Dependencias de desarrollo gráficas y de audio de raylib. En Linux, la configuración utiliza X11 (Wayland se desactiva en la compilación de GLFW).

El entorno de desarrollo del proyecto es Linux (Pop!_OS). La aplicación también se ha compilado para Windows mediante MinGW-w64. Para otras distribuciones o sistemas, consultar las [instrucciones de compilación de raylib](https://github.com/raysan5/raylib/wiki).

### Compilación para Linux

```bash
git clone https://github.com/hger4rdo/RoboticHandSimulator.git
cd RoboticHandSimulator
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/robotic_hand
```

CMake construye las bibliotecas estáticas `hand` e `interpolation` y enlaza ambas, junto con raylib, al ejecutable principal `robotic_hand`. El modo Debug mantiene habilitadas las aserciones de las pruebas.

### Demostraciones independientes

```bash
./build/finger_demo
./build/spatial_finger_demo
```

Para recompilar solamente la aplicación principal después de una modificación:

```bash
cmake --build build --target robotic_hand
./build/robotic_hand
```

## Controles

### Simulador de la mano completa

| Tecla | Acción |
|:--|:--|
| `1` / `2` / `3` / `4` / `5` | Seleccionar pulgar / índice / medio / anular / meñique. |
| `Q` / `A` | Incrementar / disminuir la flexión de la primera articulación. |
| `W` / `S` | Incrementar / disminuir la flexión de la segunda articulación. |
| `E` / `D` | Incrementar / disminuir la flexión de la tercera articulación (no disponible en el pulgar). |
| `←` / `→` | Incrementar / disminuir la orientación del dedo alrededor de Z. |
| `R` | Restablecer la mano. |
| `F1` | Abrir la mano; recuperar la orientación inicial del pulgar. |
| `F2` | Flexión predominante del índice, con flexión menor del medio y anular. |
| `F3` | Cierre palmar coordinado, incluida la orientación del pulgar. |
| `F4` | Aproximación a la pinza pulgar–índice. |
| `Ctrl` + `F12` | Iniciar / detener la grabación GIF (atajo de raylib indicado en el HUD). |
| Clic en `Switch to side/front view` | Alternar entre cámara lateral y frontal. |
| `Esc` | Cerrar la ventana. |

Durante una animación se suspende la entrada manual; otra tecla F1–F4 puede iniciar una nueva transición desde la configuración actual. `F1` no restablece las orientaciones de los otros cuatro dedos; para restablecer la mano completa se utiliza `R` cuando no hay animación activa.

El panel de estado muestra el dedo y la articulación seleccionados, su ángulo, la orientación y los FPS. Los ángulos se muestran en grados y se manejan internamente en radianes.

### Demo 2D

| Tecla | Acción |
|:--|:--|
| `Q` / `A`, `W` / `S`, `E` / `D` | Flexión / extensión de las articulaciones 1, 2 y 3, respectivamente. |
| `R` | Restablecer los ángulos. |
| `P` | Guardar captura `finger_demo.png`. |
| `Esc` | Salir. |

### Demo 3D de un dedo

| Tecla | Acción |
|:--|:--|
| `1`, `2`, `3` | Seleccionar articulación. |
| `↑` / `↓` | Incrementar / disminuir la flexión seleccionada. |
| `→` / `←` | Incrementar / disminuir la orientación del plano alrededor de Z. |
| `R` | Restablecer la configuración inicial. |
| `P` | Guardar captura `spatial_finger_demo.png`. |
| `Esc` | Salir. |

## Pruebas unitarias

Las cuatro baterías registradas en CTest evalúan el modelo y la interpolación sin inicializar una ventana gráfica.

```bash
cmake --build build
ctest --test-dir build --output-on-failure
```

| Prueba CTest | Ejecutable | Cobertura |
|:--|:--|:--|
| `FingerTest` | `test_finger` | Cinemática planar, getters, constructores y restricciones. |
| `SpatialFingerTests` | `test_spatial_finger` | Transformaciones, anclaje, conservación de longitudes, composición y límites. |
| `HandTest` | `test_hand` | Nueve casos: construcción, setters, independencia entre dedos y copias, entradas inválidas y reset. |
| `CubicSplineTest` | `test_cubic_spline` | Seis casos: recta y curva naturales, reproducción de un polinomio cúbico, reposo en los extremos, nodos repetidos y evaluación fuera del dominio. |

También se pueden ejecutar individualmente:

```bash
./build/test_finger
./build/test_spatial_finger
./build/test_hand
./build/test_cubic_spline
```

Las pruebas numéricas de `CubicSpline` utilizan tolerancia absoluta de $10^{-9}$ y excepciones para detectar fallos. Las pruebas que emplean `assert()` requieren aserciones habilitadas (sin `NDEBUG`). No existe todavía un target de pruebas independiente para `HandAnimationController`.

## Plan de desarrollo

- [x] Cinemática directa de dedos planares y espaciales; límites angulares.
- [x] Demostraciones independientes en 2D y 3D.
- [x] Clase `Hand`, configuración por defecto y renderizado de cinco dedos con palma.
- [x] Control manual de la mano, HUD y cambio de cámara.
- [x] Implementación de splines cúbicos naturales y con derivadas prescritas.
- [x] Animación mediante trayectorias articulares sincronizadas y poses predefinidas.
- [x] Pruebas de `Finger`, `SpatialFinger`, `Hand` y `CubicSpline`.
- [x] Demostraciones animadas en GIF.
- [x] Versionado y publicación de la primera Release estable (`v1.0.0`).
- [x] Generación y distribución de ejecutables Linux y Windows x86-64.
- [x] Comprobación del ejecutable en una computadora con Windows.
- [ ] Integración continua y automatización de paquetes multiplataforma.
- [ ] Pruebas específicas del controlador de animación.
- [ ] Trayectorias con poses intermedias y continuidad de velocidad al interrumpir movimientos.
- [ ] Incorporación de modelos CAD de piezas articuladas (extensión propuesta).
- [ ] Posibles extensiones: cinemática inversa y detección de colisiones.

## Tecnologías

| Tecnología | Uso |
|:--|:--|
| C++17 | Modelo cinemático, interpolación, controladores y plantillas. |
| STL | Arreglos, vectores, diccionarios, algoritmos y `std::optional`. |
| raylib 5.5 | Visualización 2D/3D y entrada interactiva. |
| CMake / CTest | Dependencias, bibliotecas estáticas, ejecutables y pruebas. |
| GCC / MinGW-w64 | Compilación nativa para Linux y compilación cruzada para Windows. |
| Git / GitHub Releases | Control de versiones y distribución de código y ejecutables. |

## Autor

**Gerardo Martínez Fuentes**  
Centro de Investigación en Matemáticas (CIMAT)  
Proyecto final de Programación

---

<div align="center">

*De las ecuaciones matemáticas al movimiento de una mano robótica.*

</div>
