/**
 * @file mainInterfaz.cpp
 * @brief Punto de entrada de la aplicación gráfica del 8-puzzle.
 */

#include "Aplicacion.h"
#include <exception>
#include <iostream>

/**
 * @brief Instancia y ejecuta la aplicación principal capturando errores inesperados.
 * @return @c 0 si la ejecución finaliza correctamente, @c 1 si ocurre un error.
 */
int main() {
    try {
        Aplicacion aplicacion;
        aplicacion.ejecutar();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Error desconocido durante la ejecucion de la aplicacion.\n";
        return 1;
    }

    return 0;
}