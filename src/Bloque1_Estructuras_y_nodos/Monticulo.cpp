/**
 * @file Monticulo.cpp
 * @brief Implementación de la clase Monticulo.
 */

#include "Monticulo.h"
#include <stdexcept>

Monticulo::Monticulo(int capacidadInicial) {
    if (capacidadInicial <= 0) {
        throw std::invalid_argument("La capacidad del monticulo debe ser mayor que 0");
    }

    capacidad_ = capacidadInicial;
    cantidad_ = 0;
    datos_ = new Nodo*[capacidad_];

    for (int i = 0; i < capacidad_; i++) {
        datos_[i] = nullptr;
    }
}

Monticulo::~Monticulo() {
    delete[] datos_;
}

bool Monticulo::tienePrioridad(const Nodo* a, const Nodo* b) {
    if (a == nullptr || b == nullptr) {
        throw std::invalid_argument("No se pueden comparar nodos nulos en el monticulo");
    }

    if (a->obtenerF() != b->obtenerF()) {
        return a->obtenerF() < b->obtenerF();
    }

    return a->obtenerH() < b->obtenerH();
}

void Monticulo::intercambiar(int i, int j) {
    if (i < 0 || i >= cantidad_ || j < 0 || j >= cantidad_) {
        throw std::out_of_range("Indice fuera de rango al intercambiar en el monticulo");
    }

    Nodo* auxiliar = datos_[i];
    datos_[i] = datos_[j];
    datos_[j] = auxiliar;
}

/**
 * @details Intercambia el nodo actual con su padre mientras tenga menor f,
 * o menor h en caso de empate en f.
 */
void Monticulo::subir(int indice) {
    if (indice < 0 || indice >= cantidad_) {
        throw std::out_of_range("Indice fuera de rango en Monticulo::subir");
    }

    while (indice > 0) {
        int padre = (indice - 1) / 2;

        if (tienePrioridad(datos_[indice], datos_[padre])) {
            intercambiar(indice, padre);
            indice = padre;
        } else {
            break;
        }
    }
}

/**
 * @details Compara el nodo actual con sus hijos izquierdo y derecho y baja
 * hacia el hijo de mayor prioridad hasta cumplir la propiedad de montículo.
 */
void Monticulo::bajar(int indice) {
    if (indice < 0 || indice >= cantidad_) {
        throw std::out_of_range("Indice fuera de rango en Monticulo::bajar");
    }

    while (true) {
        int izquierdo = 2 * indice + 1;
        int derecho = 2 * indice + 2;
        int menor = indice;

        if (izquierdo < cantidad_ && tienePrioridad(datos_[izquierdo], datos_[menor])) {
            menor = izquierdo;
        }
        if (derecho < cantidad_ && tienePrioridad(datos_[derecho], datos_[menor])) {
            menor = derecho;
        }

        if (menor == indice) {
            break;
        }

        intercambiar(indice, menor);
        indice = menor;
    }
}

/**
 * @details Reserva un arreglo del doble de capacidad, copia los punteros activos,
 * inicializa el resto en nullptr y libera el arreglo anterior.
 */
void Monticulo::duplicarCapacidad() {
    int nuevaCapacidad = capacidad_ * 2;
    Nodo** nuevosDatos = new Nodo*[nuevaCapacidad];

    for (int i = 0; i < cantidad_; i++) {
        nuevosDatos[i] = datos_[i];
    }
    for (int i = cantidad_; i < nuevaCapacidad; i++) {
        nuevosDatos[i] = nullptr;
    }

    delete[] datos_;
    datos_ = nuevosDatos;
    capacidad_ = nuevaCapacidad;
}

void Monticulo::insertar(Nodo* nodo) {
    if (nodo == nullptr) {
        throw std::invalid_argument("No se puede insertar un nodo nulo");
    }

    if (cantidad_ == capacidad_) {
        duplicarCapacidad();
    }

    datos_[cantidad_] = nodo;
    cantidad_++;
    subir(cantidad_ - 1);
}

Nodo* Monticulo::obtenerMinimo() const {
    if (cantidad_ == 0) {
        throw std::underflow_error("El monticulo esta vacio");
    }

    return datos_[0];
}

/**
 * @details Reemplaza la raíz con el último elemento del montículo, limpia su
 * posición anterior y aplica bajar(0) si aún quedan nodos.
 */
Nodo* Monticulo::extraerMinimo() {
    if (cantidad_ == 0) {
        throw std::underflow_error("El monticulo esta vacio");
    }

    Nodo* minimo = datos_[0];
    cantidad_--;

    if (cantidad_ > 0) {
        datos_[0] = datos_[cantidad_];
        datos_[cantidad_] = nullptr;
        bajar(0);
    } else {
        datos_[0] = nullptr;
    }

    return minimo;
}

bool Monticulo::estaVacio() const {
    return cantidad_ == 0;
}

int Monticulo::obtenerCantidad() const {
    return cantidad_;
}