/**
 * @file Heuristica.cpp
 * @brief Implementación de la heurística de distancia Manhattan para 8-puzzle.
 */

#include "Heuristica.h"
#include <cstdlib>
#include <stdexcept>

/**
 * @details Para cada casilla de @p actual con valor distinto de @c 0, localiza la
 * posición de esa ficha en @p meta y suma su diferencia absoluta de filas más
 * su diferencia absoluta de columnas.
 */
int HeuristicaManhattan::calcular(const Tablero& actual, const Tablero& meta) const {
    int total = 0;

    for (int posicionActual = 0; posicionActual < Tablero::TOTAL_CASILLAS; posicionActual++) {
        int ficha = actual.obtenerValor(posicionActual);

        if (ficha == 0) {
            continue;
        }

        int posicionMeta = -1;
        for (int j = 0; j < Tablero::TOTAL_CASILLAS; j++) {
            if (meta.obtenerValor(j) == ficha) {
                posicionMeta = j;
                break;
            }
        }

        if (posicionMeta == -1) {
            throw std::logic_error("La ficha del tablero actual no existe en el tablero meta");
        }

        int pasosFila = std::abs(posicionActual / Tablero::LADO - posicionMeta / Tablero::LADO);
        int pasosColumna = std::abs(posicionActual % Tablero::LADO - posicionMeta % Tablero::LADO);

        total += pasosFila + pasosColumna;
    }

    return total;
}