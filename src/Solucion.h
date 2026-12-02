#ifndef SOLUCION_H
#define SOLUCION_H

#include "Tablero.h"

/**
 * @brief Resultado de resolver un puzzle: la lista de movimientos del hueco.
 *
 * Guarda los movimientos en un arreglo dinamico, en el orden en que hay que
 * hacerlos para llegar de un tablero a otro.
 */
class Solucion
{
    public:
        /// Crea una solucion vacia (sin movimientos).
        Solucion();

        /// Libera el arreglo de movimientos.
        ~Solucion();

        /// Una solucion no se copia, para evitar liberar dos veces el mismo arreglo.
        Solucion(const Solucion&) = delete;
        Solucion& operator=(const Solucion&) = delete;

        /**
         * @brief Reemplaza los movimientos guardados por una copia de los recibidos.
         * @param movimientos Arreglo con los movimientos, en orden.
         * @param cantidad Cuantos movimientos tiene el arreglo (0 o mas).
         * @throw invalid_argument si la cantidad es negativa, o si es mayor que 0 y el arreglo es nulo.
         */
        void guardar(const Tablero::Direccion* movimientos, int cantidad);

        /// Borra los movimientos guardados: la solucion queda vacia.
        void limpiar();

        /**
         * @brief Indica cuantos movimientos tiene la solucion.
         * @return Cantidad de movimientos.
         */
        int obtenerCantidad() const;

        /**
         * @brief Devuelve el movimiento de una posicion de la solucion.
         * @param posicion Posicion del movimiento (0 es el primero).
         * @return La direccion en que se mueve el hueco.
         * @throw out_of_range si la posicion no existe.
         */
        Tablero::Direccion obtenerMovimiento(int posicion) const;

    private:
        Tablero::Direccion* movimientos_;   // Arreglo dinamico de movimientos
        int cantidad_;                      // Cuantos movimientos hay
};

#endif