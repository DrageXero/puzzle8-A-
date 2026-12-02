#ifndef SOLUCIONADOR_H
#define SOLUCIONADOR_H

#include "Tablero.h"
#include "Solucion.h"

/**
 * @brief Clase base abstracta de los algoritmos que resuelven el 8-puzzle.
 *
 * Define lo que todo solucionador debe saber hacer. Cada algoritmo concreto
 * (por ejemplo A*) hereda de esta clase y lo implementa a su manera, de modo
 * que el resto del programa puede usar cualquiera sin cambiar su codigo
 * (polimorfismo).
 */
class Solucionador
{
    public:
        /// Destructor virtual: permite borrar un solucionador concreto desde un puntero a la base.
        virtual ~Solucionador() {}

        /**
         * @brief Busca los movimientos que llevan de un tablero a otro.
         * @param inicio Tablero de partida.
         * @param meta Tablero que se quiere alcanzar.
         * @param solucion Aqui se guardan los movimientos (queda vacia si no hay solucion).
         * @return true si hay solucion, false si el tablero no puede llegar a la meta.
         */
        virtual bool resolver(const Tablero& inicio, const Tablero& meta, Solucion& solucion) = 0;

        /**
         * @brief Indica cuantos estados exploro el algoritmo en la ultima busqueda.
         * @return Cantidad de estados explorados.
         */
        virtual int obtenerEstadosExplorados() const = 0;
};

#endif