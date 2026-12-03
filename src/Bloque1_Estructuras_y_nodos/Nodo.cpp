/**
 * @file Nodo.cpp
 * @brief Implementación de los métodos de la clase Nodo.
 */

#include "Nodo.h"
#include <stdexcept>

/**
 * @details Valida que @p g y @p h sean no negativos antes de inicializar el nodo,
 * evitando estados con costos inválidos desde su creación.
 */
Nodo::Nodo(const Tablero& tablero, int g, int h, Nodo* padre, Tablero::Direccion movimiento)
    : tablero_(tablero), g_(g), h_(h), padre_(padre), movimiento_(movimiento) {
    if (g_ < 0 || h_ < 0) {
        throw std::invalid_argument("Los costos g y h del nodo no pueden ser negativos.");
    }
}

const Tablero& Nodo::obtenerTablero() const {
    return tablero_;
}

int Nodo::obtenerG() const {
    return g_;
}

int Nodo::obtenerH() const {
    return h_;
}

int Nodo::obtenerF() const {
    return g_ + h_;
}

Nodo* Nodo::obtenerPadre() const {
    return padre_;
}

Tablero::Direccion Nodo::obtenerMovimiento() const {
    return movimiento_;
}

bool Nodo::esRaiz() const {
    return padre_ == nullptr;
}