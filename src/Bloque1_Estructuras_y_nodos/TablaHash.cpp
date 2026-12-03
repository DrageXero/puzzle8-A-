/**
 * @file TablaHash.cpp
 * @brief Implementación de la clase TablaHash.
 */

#include "TablaHash.h"
#include <stdexcept>

TablaHash::TablaHash(int tamano) {
    if (tamano <= 0) {
        throw std::invalid_argument("El tamano de la tabla debe ser mayor que 0");
    }

    tamano_ = tamano;
    cantidad_ = 0;
    tabla_ = new NodoClave*[tamano_];

    for (int i = 0; i < tamano_; i++) {
        tabla_[i] = nullptr;
    }
}

/**
 * @details Recorre todas las cubetas liberando cada @c NodoClave de su lista
 * enlazada y finalmente libera el arreglo dinámico @c tabla_.
 */
TablaHash::~TablaHash() {
    if (tabla_ == nullptr) {
        return;
    }

    for (int i = 0; i < tamano_; i++) {
        NodoClave* actual = tabla_[i];
        while (actual != nullptr) {
            NodoClave* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        tabla_[i] = nullptr;
    }

    delete[] tabla_;
    tabla_ = nullptr;
    cantidad_ = 0;
}

/**
 * @details Aplica @c clave % tamano_ y, si el resultado es negativo, suma @c tamano_
 * para garantizar un índice no negativo en @c [0, tamano_ - 1].
 */
int TablaHash::calcularIndice(long clave) const {
    if (tabla_ == nullptr || tamano_ <= 0) {
        throw std::underflow_error("La tabla hash no esta inicializada correctamente");
    }

    long indice = clave % tamano_;
    if (indice < 0) {
        indice += tamano_;
    }
    return static_cast<int>(indice);
}

TablaHash::NodoClave* TablaHash::buscarNodo(long clave) const {
    NodoClave* actual = tabla_[calcularIndice(clave)];

    while (actual != nullptr) {
        if (actual->clave == clave) {
            return actual;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

bool TablaHash::contiene(long clave) const {
    return buscarNodo(clave) != nullptr;
}

int TablaHash::buscar(long clave) const {
    NodoClave* nodo = buscarNodo(clave);

    if (nodo == nullptr) {
        return -1;
    }
    return nodo->valor;
}

/**
 * @details Verifica que @p valor no sea negativo y que la clave no exista ya;
 * luego inserta un nuevo @c NodoClave al frente de la cubeta correspondiente.
 */
bool TablaHash::insertar(long clave, int valor) {
    if (valor < 0) {
        throw std::invalid_argument("El valor asociado a la clave no puede ser negativo");
    }

    if (contiene(clave)) {
        return false;
    }

    int indice = calcularIndice(clave);

    NodoClave* nuevo = new NodoClave;
    nuevo->clave = clave;
    nuevo->valor = valor;
    nuevo->siguiente = tabla_[indice];
    tabla_[indice] = nuevo;
    cantidad_++;

    return true;
}

int TablaHash::obtenerCantidad() const {
    return cantidad_;
}