/**
 * @file Solucionador.cpp
 * @brief Implementación de los métodos comunes de la clase base Solucionador.
 */

#include "Solucionador.h"
#include <stdexcept>

/**
 * @details Si @p actual ya coincide con @p meta, no hay sugerencia que hacer.
 * En caso contrario, invoca @c resolver() sobre una instancia local de @c Solucion
 * y, si hay al menos un movimiento, extrae el primero como sugerencia.
 */
bool Solucionador::sugerirJugada(const Tablero& actual, const Tablero& meta,
                                 Tablero::Direccion& direccion) {
    if (actual == meta) {
        return false;
    }

    Solucion solucion;
    if (!resolver(actual, meta, solucion)) {
        return false;
    }

    if (solucion.obtenerCantidad() == 0) {
        return false;
    }

    direccion = solucion.obtenerMovimiento(0);
    return true;
}

/**
 * @details Verifica primero que @p direccion sea un movimiento válido en @p tablero
 * y luego calcula la casilla adyacente en esa dirección respecto a la posición del @c 0.
 */
int Solucionador::obtenerPosicionFichaAMover(const Tablero& tablero,
                                             Tablero::Direccion direccion) {
    if (!tablero.puedeMover(direccion)) {
        throw std::invalid_argument("La direccion indicada no es valida para el tablero actual");
    }

    int posicion = tablero.obtenerPosicionVacio();

    switch (direccion) {
        case Tablero::Direccion::ARRIBA:    return posicion - Tablero::LADO;
        case Tablero::Direccion::ABAJO:     return posicion + Tablero::LADO;
        case Tablero::Direccion::IZQUIERDA: return posicion - 1;
        case Tablero::Direccion::DERECHA:   return posicion + 1;
    }

    throw std::invalid_argument("Direccion de movimiento desconocida");
}