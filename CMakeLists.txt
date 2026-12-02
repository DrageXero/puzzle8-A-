cmake_minimum_required(VERSION 3.16)
project(Puzzle8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

add_library(nucleo
    src/Tablero.cpp
    src/Heuristica.cpp
    src/Monticulo.cpp
    src/Nodo.cpp
    src/PilaNodos.cpp
    src/RegistroNodos.cpp
    src/TablaHash.cpp
    src/GrafoEstados.cpp
    src/Solucion.cpp
    src/Solucionador.cpp
    src/SolucionadorAEstrella.cpp)
target_include_directories(nucleo PUBLIC src)

add_executable(prueba_sugerencia src/prueba_sugerencia.cpp)
target_link_libraries(prueba_sugerencia PRIVATE nucleo)

add_executable(puzzle8 src/mainInterfaz.cpp)
target_link_libraries(puzzle8 PRIVATE nucleo SFML::Graphics SFML::Window SFML::System SFML::Audio)