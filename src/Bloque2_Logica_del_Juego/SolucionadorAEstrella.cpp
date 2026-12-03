/**
 * @file SolucionadorAEstrella.cpp
 * @brief Implementación del algoritmo A* en la clase SolucionadorAEstrella.
 */

#include "SolucionadorAEstrella.h"
#include "GrafoEstados.h"
#include "Monticulo.h"
#include "PilaNodos.h"
#include "RegistroNodos.h"
#include <stdexcept>

SolucionadorAEstrella::SolucionadorAEstrella(const Heuristica& heuristica)
    : heuristica_(heuristica), estadosExplorados_(0) {}

/**
 * @details Apila los nodos desde @p nodoMeta hasta la raíz siguiendo @c obtenerPadre(),
 * descarta el nodo raíz (que no tiene movimiento asociado) y desapila los restantes
 * para guardar los movimientos en orden cronológico en @p solucion.
 */
void SolucionadorAEstrella::reconstruirCamino(Nodo* nodoMeta, Solucion& solucion) const {
    if (nodoMeta == nullptr) {
        throw std::invalid_argument("No se puede reconstruir el camino desde un nodo nulo");
    }

    PilaNodos pila;
    Nodo* actual = nodoMeta;

    while (actual != nullptr) {
        pila.apilar(actual);
        actual = actual->obtenerPadre();
    }

    if (pila.estaVacia()) {
        throw std::underflow_error("La pila de reconstruccion no contiene nodos");
    }

    int cantidad = pila.obtenerCantidad() - 1;
    Tablero::Direccion* movimientos = nullptr;

    if (cantidad > 0) {
        movimientos = new Tablero::Direccion[cantidad];
    }

    pila.desapilar();

    try {
        for (int i = 0; i < cantidad; i++) {
            movimientos[i] = pila.desapilar()->obtenerMovimiento();
        }
        solucion.guardar(movimientos, cantidad);
    } catch (...) {
        delete[] movimientos;
        throw;
    }

    delete[] movimientos;
}

/**
 * @details Verifica primero la paridad de inversiones entre @p inicio y @p meta.
 * Si es alcanzable, inicializa el nodo raíz, lo inserta en el grafo y en el
 * montículo, y expande iterativamente el nodo con menor @c f = g + h hasta
 * encontrar @p meta o agotar los estados pendientes.
 */
bool SolucionadorAEstrella::resolver(const Tablero& inicio, const Tablero& meta, Solucion& solucion) {
    solucion.limpiar();
    estadosExplorados_ = 0;

    if (!inicio.puedeLlegarA(meta)) {
        return false;
    }

    GrafoEstados grafo;
    Monticulo pendientes;
    RegistroNodos registro;

    const Tablero::Direccion direcciones[4] = {
        Tablero::Direccion::ARRIBA,
        Tablero::Direccion::ABAJO,
        Tablero::Direccion::IZQUIERDA,
        Tablero::Direccion::DERECHA
    };

    Nodo* nodoInicial = registro.crear(inicio, 0, heuristica_.calcular(inicio, meta),
                                       nullptr, Tablero::Direccion::ARRIBA);
    grafo.agregarEstado(inicio);
    pendientes.insertar(nodoInicial);

    while (!pendientes.estaVacio()) {
        Nodo* actual = pendientes.extraerMinimo();
        int indiceActual = grafo.obtenerIndice(actual->obtenerTablero());

        if (indiceActual == -1 || grafo.estaExplorado(indiceActual)) {
            continue;
        }

        if (actual->obtenerTablero() == meta) {
            reconstruirCamino(actual, solucion);
            return true;
        }

        grafo.marcarExplorado(indiceActual);
        estadosExplorados_++;

        for (int i = 0; i < 4; i++) {
            if (!actual->obtenerTablero().puedeMover(direcciones[i])) {
                continue;
            }

            Tablero tableroHijo = actual->obtenerTablero();
            tableroHijo.mover(direcciones[i]);

            int indiceHijo = grafo.agregarEstado(tableroHijo);
            grafo.agregarArista(indiceActual, indiceHijo, direcciones[i]);

            if (grafo.estaExplorado(indiceHijo)) {
                continue;
            }

            Nodo* hijo = registro.crear(tableroHijo, actual->obtenerG() + 1,
                                        heuristica_.calcular(tableroHijo, meta),
                                        actual, direcciones[i]);
            pendientes.insertar(hijo);
        }
    }

    return false;
}

int SolucionadorAEstrella::obtenerEstadosExplorados() const {
    return estadosExplorados_;
}