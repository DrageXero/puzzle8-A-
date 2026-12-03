cmake_minimum_required(VERSION 3.16)
project(Puzzle8_AEstrella LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Busca SFML 3 (si usas SFML 2, cambia a: find_package(SFML 2.5 COMPONENTS graphics audio window system REQUIRED))
find_package(SFML 3 COMPONENTS Graphics Audio REQUIRED)

set(FUENTES_BLOQUE1
    src/Bloque1_Estructuras_y_nodos/GrafoEstados.cpp
    src/Bloque1_Estructuras_y_nodos/Monticulo.cpp
    src/Bloque1_Estructuras_y_nodos/Nodo.cpp
    src/Bloque1_Estructuras_y_nodos/PilaNodos.cpp
    src/Bloque1_Estructuras_y_nodos/RegistroNodos.cpp
    src/Bloque1_Estructuras_y_nodos/TablaHash.cpp
)

set(FUENTES_BLOQUE2
    src/Bloque2_Logica_del_Juego/Heuristica.cpp
    src/Bloque2_Logica_del_Juego/ReglasJuego.cpp
    src/Bloque2_Logica_del_Juego/Solucion.cpp
    src/Bloque2_Logica_del_Juego/Solucionador.cpp
    src/Bloque2_Logica_del_Juego/SolucionadorAEstrella.cpp
    src/Bloque2_Logica_del_Juego/Tablero.cpp
)

set(FUENTES_BLOQUE3
    src/Bloque3_Interfaz/Aplicacion.cpp
    src/Bloque3_Interfaz/ComponentesUI.cpp
    src/Bloque3_Interfaz/mainInterfaz.cpp
    src/Bloque3_Interfaz/PantallaInteligente.cpp
    src/Bloque3_Interfaz/PantallaJuego.cpp
    src/Bloque3_Interfaz/Pantallas.cpp
)

add_executable(puzzle8
    ${FUENTES_BLOQUE1}
    ${FUENTES_BLOQUE2}
    ${FUENTES_BLOQUE3}
)

target_include_directories(puzzle8 PRIVATE
    src/Bloque1_Estructuras_y_nodos
    src/Bloque2_Logica_del_Juego
    src/Bloque3_Interfaz
)

if(MSVC)
    target_compile_options(puzzle8 PRIVATE /W4)
else()
    target_compile_options(puzzle8 PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(puzzle8 PRIVATE
    SFML::Graphics
    SFML::Audio
)