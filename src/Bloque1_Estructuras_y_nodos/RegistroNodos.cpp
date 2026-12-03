/**
 * @file RegistroNodos.cpp
 * @brief Implementación de la clase RegistroNodos.
 */

#include "RegistroNodos.h"
#include <stdexcept>

RegistroNodos::RegistroNodos(int capacidadInicial) {
    if (capacidadInicial <= 0) {
        throw std::invalid_argument("La capacidad del registro debe ser mayor que 0");
    }

    capacidad_ = capacidadInicial;
    cantidad_ = 0;
    nodos_ = new Nodo*[capacidad_];

    for (int i = 0; i < capacidad_; i++) {
        nodos_[i] = nullptr;
    }
}

/**
 * @details Libera cada @c Nodo asignado dinámicamente con @c delete y luego
 * libera el arreglo @c nodos_ con @c delete[].
 */
RegistroNodos::~RegistroNodos() {
    for (int i = 0; i < cantidad_; i++) {
        delete nodos_[i];
        nodos_[i] = nullptr;
    }

    delete[] nodos_;
    nodos_ = nullptr;
    cantidad_ = 0;
}

/**
 * @details Reserva un arreglo del doble de capacidad, copia las direcciones ya
 * registradas, inicializa en @c nullptr las nuevas posiciones y libera el anterior.
 */
void RegistroNodos::duplicarCapacidad() {
    int nuevaCapacidad = capacidad_ * 2;
    Nodo** nuevos = new Nodo*[nuevaCapacidad];

    for (int i = 0; i < cantidad_; i++) {
        nuevos[i] = nodos_[i];
    }
    for (int i = cantidad_; i < nuevaCapacidad; i++) {
        nuevos[i] = nullptr;
    }

    delete[] nodos_;
    nodos_ = nuevos;
    capacidad_ = nuevaCapacidad;
}

/**
 * @details Valida @p g y @p h, redimensiona el arreglo si está lleno, instancia el
 * @c Nodo en el heap, lo guarda en @c nodos_ y devuelve su dirección.
 */
Nodo* RegistroNodos::crear(const Tablero& tablero, int g, int h, Nodo* padre, Tablero::Direccion movimiento) {
    if (g < 0 || h < 0) {
        throw std::invalid_argument("Los costos g y h no pueden ser negativos al crear un nodo");
    }

    if (cantidad_ == capacidad_) {
        duplicarCapacidad();
    }

    Nodo* nuevo = new Nodo(tablero, g, h, padre, movimiento);
    nodos_[cantidad_] = nuevo;
    cantidad_++;

    return nuevo;
}

int RegistroNodos::obtenerCantidad() const {
    return cantidad_;
}