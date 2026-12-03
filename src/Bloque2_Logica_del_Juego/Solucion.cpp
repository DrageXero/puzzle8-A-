/**
 * @file Solucion.cpp
 * @brief Implementación de la clase Solucion.
 */

#include "Solucion.h"
#include <stdexcept>

Solucion::Solucion() : movimientos_(nullptr), cantidad_(0) {}

/**
 * @details Delega en @c limpiar() para liberar @c movimientos_ de forma segura.
 */
Solucion::~Solucion() {
    limpiar();
}

/**
 * @details Valida los argumentos, libera cualquier arreglo previo con @c limpiar()
 * y, si @p cantidad > 0, reserva un nuevo arreglo y copia los movimientos.
 */
void Solucion::guardar(const Tablero::Direccion* movimientos, int cantidad) {
    if (cantidad < 0 || (cantidad > 0 && movimientos == nullptr)) {
        throw std::invalid_argument("Movimientos invalidos para guardar en la solucion");
    }

    limpiar();

    if (cantidad > 0) {
        movimientos_ = new Tablero::Direccion[cantidad];
        for (int i = 0; i < cantidad; i++) {
            movimientos_[i] = movimientos[i];
        }
    }
    cantidad_ = cantidad;
}

/**
 * @details Libera @c movimientos_ con @c delete[] si está asignado y restablece
 * el puntero a @c nullptr y @c cantidad_ a @c 0.
 */
void Solucion::limpiar() {
    delete[] movimientos_;
    movimientos_ = nullptr;
    cantidad_ = 0;
}

int Solucion::obtenerCantidad() const {
    return cantidad_;
}

Tablero::Direccion Solucion::obtenerMovimiento(int posicion) const {
    if (posicion < 0 || posicion >= cantidad_ || movimientos_ == nullptr) {
        throw std::out_of_range("La solucion no tiene ese movimiento");
    }
    return movimientos_[posicion];
}