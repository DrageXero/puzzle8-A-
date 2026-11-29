#ifndef MONTICULO_H
#define MONTICULO_H

#include "Nodo.h"

/**
 * @brief Monticulo de minimos (cola de prioridad) de nodos de busqueda.
 *
 * Guarda punteros a Nodo en un arreglo dinamico que representa un arbol binario
 * casi completo: el padre de i esta en (i-1)/2 y sus hijos en 2i+1 y 2i+2.
 * En la raiz (posicion 0) siempre esta el nodo con menor f = g + h.
 * El monticulo NO es dueno de los nodos: solo guarda sus direcciones.
 */
class Monticulo
{
    public:
        /**
         * @brief Crea un monticulo vacio.
         * @param capacidadInicial Cantidad de nodos que caben al inicio (mayor que 0).
         * @throw invalid_argument si la capacidad no es mayor que 0.
         */
        explicit Monticulo(int capacidadIncial = 16);

         ~Monticulo();

         Monticulo(const Monticulo&) = delete;
         Monticulo& operator=(const Monticulo&) = delete;

        /**
         * @brief Inserta un nodo y lo acomoda para conservar el orden del monticulo.
         * @param nodo Nodo a insertar.
         * @throw invalid_argument si el puntero es nulo.
         */

        void insertar(Nodo* nodo);

        /**
         * @brief Devuelve el nodo con menor f sin sacarlo.
         * @return Puntero al nodo con menor f.
         * @throw underflow_error si el monticulo esta vacio.
         */
        Nodo* obtenerMinimo() const;

        /**
         * @brief Saca y devuelve el nodo con menor f.
         * @return Puntero al nodo con menor f.
         * @throw underflow_error si el monticulo esta vacio.
         */
        Nodo* extraerMinimo();

        /**
         * @brief Indica si el monticulo no tiene nodos.
         * @return true si no hay nodos guardados.
         */
        bool estaVacio() const;

        /**
         * @brief Indica cuantos nodos hay guardados.
         * @return Cantidad de nodos en el monticulo.
         */

         int obtenerCantidad() const;

    private:
        Nodo** datos_;
        int capacidad_;
        int cantidad_;

        /**
         * @brief Indica si el nodo a debe salir antes que el nodo b.
         * @param a Primer nodo.
         * @param b Segundo nodo.
         * @return true si a tiene menor f; si empatan en f, true si tiene menor h.
         */
        static bool tienePrioridad(const Nodo* a, const Nodo* b);

        /**
         * @brief Intercambia los nodos de dos posiciones del arreglo.
         * @param i Primera posicion.
         * @param j Segunda posicion.
         */
        void intercambiar(int i, int j);

        /**
         * @brief Sube un nodo mientras sea mejor que su padre.
         * @param indice Posicion del nodo que se acomoda.
         */
        void subir(int indice);

        /**
         * @brief Baja un nodo mientras algun hijo sea mejor que el.
         * @param indice Posicion del nodo que se acomoda.
         */
        void bajar(int indice);

        /// Duplica el tamano del arreglo cuando se llena.
        void duplicarCapacidad();
};

#endif