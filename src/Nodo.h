#ifndef NODO_H
#define NODO_H

#include "Tablero.h"

/**
 * @brief Un nodo de la busqueda A*: un tablero mas el costo para llegar a el.
 *
 * Guarda g (movimientos hechos), h (estimacion de lo que falta), el nodo padre
 * y el movimiento que llevo a este estado. El valor f = g + h se calcula.
 */
class Nodo
{
    public:
        /**
         * @brief Crea un nodo.
         * @param tablero Estado del tablero en este nodo.
         * @param g Movimientos hechos desde el inicio hasta este nodo.
         * @param h Estimacion de movimientos que faltan hasta la meta.
         * @param padre Nodo del que viene (nullptr si es el nodo inicial).
         * @param movimiento Direccion del hueco que llevo a este estado.
         */
        Nodo(const Tablero& tablero, int g, int h, Nodo* padre, Tablero::Direccion movimiento);

        /// Devuelve el tablero de este nodo.
        const Tablero& obtenerTablero() const;

        /// Devuelve g: los movimientos hechos hasta llegar aqui.
        int obtenerG() const;

        /// Devuelve h: la estimacion de lo que falta.
        int obtenerH() const;

        /// Devuelve f = g + h, la prioridad del nodo.
        int obtenerF() const;

        /// Devuelve el nodo padre (nullptr si es el nodo inicial).
        Nodo* obtenerPadre() const;

        /// Devuelve la direccion del hueco que llevo a este estado.
        Tablero::Direccion obtenerMovimiento() const;

        /// Indica si es el nodo inicial (no tiene padre).
        bool esRaiz() const;

    private:
        Tablero tablero_;                // Estado del tablero
        int g_;                          // Costo real desde el inicio
        int h_;                          // Estimacion hasta la meta
        Nodo* padre_;                    // Nodo anterior (no se borra desde aqui)
        Tablero::Direccion movimiento_;  // Jugada que llevo a este nodo
};

#endif