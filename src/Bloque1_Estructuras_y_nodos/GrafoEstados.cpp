/**
 * @file GrafoEstados.cpp
 * @brief Implementación de la clase GrafoEstados.
 */

#include "GrafoEstados.h"
#include <stdexcept>

GrafoEstados::GrafoEstados(int capacidadInicial) {
    if (capacidadInicial <= 0) {
        throw std::invalid_argument("La capacidad del grafo debe ser mayor que 0");
    }

    capacidad_ = capacidadInicial;
    cantidadVertices_ = 0;
    cantidadAristas_ = 0;
    vertices_ = new Vertice[capacidad_];

    for (int i = 0; i < capacidad_; i++) {
        vertices_[i].aristas = nullptr;
        vertices_[i].explorado = false;
    }
}

/**
 * @details Recorre cada vértice activo liberando su lista enlazada de @c Arista
 * nodo por nodo y finalmente libera el arreglo dinámico @c vertices_.
 */
GrafoEstados::~GrafoEstados() {
    for (int i = 0; i < cantidadVertices_; i++) {
        Arista* actual = vertices_[i].aristas;
        while (actual != nullptr) {
            Arista* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        vertices_[i].aristas = nullptr;
    }

    delete[] vertices_;
    vertices_ = nullptr;
}

void GrafoEstados::validarIndice(int indice) const {
    if (indice < 0 || indice >= cantidadVertices_) {
        throw std::out_of_range("El vertice no existe en el grafo");
    }
}

/**
 * @details Reserva un arreglo de @c Vertice del doble de capacidad, copia los
 * vértices existentes (conservando las cabezas de las listas de aristas),
 * inicializa las nuevas posiciones y libera el arreglo anterior.
 */
void GrafoEstados::duplicarCapacidad() {
    int nuevaCapacidad = capacidad_ * 2;
    Vertice* nuevos = new Vertice[nuevaCapacidad];

    for (int i = 0; i < cantidadVertices_; i++) {
        nuevos[i] = vertices_[i];
    }
    for (int i = cantidadVertices_; i < nuevaCapacidad; i++) {
        nuevos[i].aristas = nullptr;
        nuevos[i].explorado = false;
    }

    delete[] vertices_;
    vertices_ = nuevos;
    capacidad_ = nuevaCapacidad;
}

/**
 * @details Consulta la clave del tablero en @c indices_; si ya existe, devuelve
 * su índice sin duplicar vértices. En caso contrario, redimensiona si es
 * necesario, agrega el vértice y registra su índice en la tabla hash.
 */
int GrafoEstados::agregarEstado(const Tablero& tablero) {
    long clave = tablero.obtenerClave();
    int existente = indices_.buscar(clave);

    if (existente != -1) {
        return existente;
    }

    if (cantidadVertices_ == capacidad_) {
        duplicarCapacidad();
    }

    int nuevo = cantidadVertices_;
    vertices_[nuevo].tablero = tablero;
    vertices_[nuevo].aristas = nullptr;
    vertices_[nuevo].explorado = false;
    indices_.insertar(clave, nuevo);
    cantidadVertices_++;

    return nuevo;
}

bool GrafoEstados::existeEstado(const Tablero& tablero) const {
    return indices_.contiene(tablero.obtenerClave());
}

int GrafoEstados::obtenerIndice(const Tablero& tablero) const {
    return indices_.buscar(tablero.obtenerClave());
}

Tablero GrafoEstados::obtenerTablero(int indice) const {
    validarIndice(indice);
    return vertices_[indice].tablero;
}

bool GrafoEstados::tieneArista(int origen, int destino) const {
    validarIndice(origen);
    validarIndice(destino);

    Arista* actual = vertices_[origen].aristas;
    while (actual != nullptr) {
        if (actual->destino == destino) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

/**
 * @details Valida ambos índices (a través de @c tieneArista), rechaza auto-aristas
 * y, si la arista no existe, inserta una nueva @c Arista al inicio de la lista
 * de @p origen.
 */
bool GrafoEstados::agregarArista(int origen, int destino, Tablero::Direccion movimiento) {
    if (tieneArista(origen, destino)) {
        return false;
    }
    if (origen == destino) {
        throw std::invalid_argument("No se permite agregar una arista de un vertice hacia si mismo");
    }

    Arista* nueva = new Arista;
    nueva->destino = destino;
    nueva->movimiento = movimiento;
    nueva->siguiente = vertices_[origen].aristas;
    vertices_[origen].aristas = nueva;
    cantidadAristas_++;

    return true;
}

int GrafoEstados::obtenerGrado(int indice) const {
    validarIndice(indice);

    int grado = 0;
    Arista* actual = vertices_[indice].aristas;
    while (actual != nullptr) {
        grado++;
        actual = actual->siguiente;
    }
    return grado;
}

void GrafoEstados::marcarExplorado(int indice) {
    validarIndice(indice);
    vertices_[indice].explorado = true;
}

bool GrafoEstados::estaExplorado(int indice) const {
    validarIndice(indice);
    return vertices_[indice].explorado;
}

int GrafoEstados::obtenerCantidadVertices() const {
    return cantidadVertices_;
}

int GrafoEstados::obtenerCantidadAristas() const {
    return cantidadAristas_;
}