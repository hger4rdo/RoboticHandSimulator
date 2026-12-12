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

# Crear el ejecutable
add_executable(robotic_hand
    src/main.cpp
)

# Directorio de encabezados
target_include_directories(robotic_hand PRIVATE include)

# Enlazar raylib
target_link_libraries(robotic_hand PRIVATE raylib)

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