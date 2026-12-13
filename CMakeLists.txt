cmake_minimum_required(VERSION 3.20)

project(RoboticHandSimulator VERSION 0.1.0 LANGUAGES C CXX)

# Estandar de C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Configuracion para clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Gestion de dependencias
include(FetchContent)

# Configuracion de raylib
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# Configuracion grafica para Linux
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(GLFW_BUILD_X11 ON CACHE BOOL "" FORCE)
    set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
endif()

# Descargar raylib
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

# No exportar las instrucciones de dependencias externas
set(CMAKE_EXPORT_COMPILE_COMMANDS OFF)

FetchContent_MakeAvailable(raylib)

# Exportar las instrucciones de nuestro proyecto
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# BIBLIOTECA DE CINEMATICA

# Crear la biblioteca estatica
add_library(hand STATIC
    src/Hand.cpp
    src/HandFactory.cpp
)

target_include_directories(hand PUBLIC include)

# Biblioteca de interpolación
add_library(interpolation STATIC
    src/interpolation/CubicSpline.cpp
)

target_include_directories(interpolation PUBLIC include)


# Ejecutable Principal
add_executable(robotic_hand
    main.cpp
)

# Enlazar raylib
target_link_libraries(robotic_hand PRIVATE raylib hand
                interpolation)

# =========================================================
# UNIT TESTS
# =========================================================

enable_testing()

# Pruebas unitarias de FInger

add_executable(test_finger tests/test_finger.cpp)
target_include_directories(test_finger PRIVATE include)

add_test(NAME FingerTest COMMAND test_finger)

# Pruebas unitarias de SpatialFinger
add_executable(test_spatial_finger
    tests/test_spatial_finger.cpp
)

target_include_directories(test_spatial_finger PRIVATE include)

add_test(
    NAME SpatialFingerTests
    COMMAND test_spatial_finger
)

# Pruebas unitarias de Hand
add_executable(test_hand
    tests/test_hand.cpp
)

target_link_libraries(test_hand PRIVATE hand)

add_test(NAME HandTest COMMAND test_hand)


# Pruebas unitarias de interpolación
add_executable(test_cubic_spline
    tests/test_cubic_spline.cpp
)

target_link_libraries(test_cubic_spline PRIVATE interpolation)

add_test(
    NAME CubicSplineTest
    COMMAND test_cubic_spline
)

# =========================================================
# EXAMPLES
# =========================================================

add_executable(finger_demo
                examples/finger_demo.cpp
)
target_include_directories(finger_demo PRIVATE include)
target_link_libraries(finger_demo PRIVATE raylib)

add_executable(spatial_finger_demo
    examples/spatial_finger_demo.cpp
)

target_include_directories(spatial_finger_demo PRIVATE include)

target_link_libraries(spatial_finger_demo PRIVATE raylib)