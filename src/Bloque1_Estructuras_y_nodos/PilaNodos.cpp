/**
 * @file PilaNodos.cpp
 * @brief Implementación de la clase PilaNodos.
 */

#include "PilaNodos.h"
#include <stdexcept>

PilaNodos::PilaNodos() : tope_(nullptr), cantidad_(0) {}

/**
 * @details Recorre la lista enlazada desde @c tope_ y libera cada @c ElementoPila
 * con @c delete sin tocar los objetos @c Nodo apuntados.
 */
PilaNodos::~PilaNodos() {
    while (tope_ != nullptr) {
        ElementoPila* siguiente = tope_->siguiente;
        delete tope_;
        tope_ = siguiente;
    }
    cantidad_ = 0;
}

/**
 * @details Reserva un nuevo @c ElementoPila, lo enlaza delante de @c tope_ y
 * actualiza el tope y el contador en tiempo $O(1)$.
 */
void PilaNodos::apilar(Nodo* nodo) {
    if (nodo == nullptr) {
        throw std::invalid_argument("No se puede apilar un nodo nulo");
    }

    ElementoPila* nuevo = new ElementoPila;
    nuevo->dato = nodo;
    nuevo->siguiente = tope_;
    tope_ = nuevo;
    cantidad_++;
}

/**
 * @details Verifica que la pila no esté vacía, guarda el puntero del tope,
 * avanza @c tope_ al siguiente elemento, libera el nodo interno y decrementa @c cantidad_.
 */
Nodo* PilaNodos::desapilar() {
    if (tope_ == nullptr || cantidad_ <= 0) {
        throw std::underflow_error("La pila esta vacia");
    }

    ElementoPila* viejo = tope_;
    Nodo* dato = viejo->dato;
    tope_ = viejo->siguiente;
    delete viejo;
    cantidad_--;

    return dato;
}

Nodo* PilaNodos::obtenerTope() const {
    if (tope_ == nullptr || cantidad_ <= 0) {
        throw std::underflow_error("La pila esta vacia");
    }

    return tope_->dato;
}

bool PilaNodos::estaVacia() const {
    return tope_ == nullptr;
}

int PilaNodos::obtenerCantidad() const {
    return cantidad_;
}