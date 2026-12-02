#ifndef REGISTRONODOS_H
#define REGISTRONODOS_H

#include "Nodo.h"

/**
 * @brief Crea nodos de busqueda y se encarga de borrarlos todos al final.
 *
 * A* crea muchos nodos con new y los demas objetos solo guardan su direccion.
 * Este registro es el unico dueno de esos nodos: los guarda en un arreglo
 * dinamico y, al destruirse, hace el delete de cada uno (sin fugas de memoria).
 */
class RegistroNodos
{
    public:
        /**
         * @brief Crea un registro vacio.
         * @param capacidadInicial Nodos que caben al inicio (mayor que 0).
         * @throw invalid_argument si la capacidad no es mayor que 0.
         */
        explicit RegistroNodos(int capacidadInicial = 1024);

        /// Borra todos los nodos creados y libera el arreglo.
        ~RegistroNodos();

        /// Un registro no se copia, para evitar borrar dos veces los mismos nodos.
        RegistroNodos(const RegistroNodos&) = delete;
        RegistroNodos& operator=(const RegistroNodos&) = delete;

        /**
         * @brief Crea un nodo nuevo con new y lo guarda para borrarlo despues.
         * @param tablero Estado del tablero del nodo.
         * @param g Movimientos hechos desde el inicio.
         * @param h Estimacion de lo que falta.
         * @param padre Nodo del que viene (nullptr si es el inicial).
         * @param movimiento Direccion que llevo a este estado.
         * @return Puntero al nodo creado (el registro sigue siendo su dueno).
         */
        Nodo* crear(const Tablero& tablero, int g, int h, Nodo* padre, Tablero::Direccion movimiento);

        /**
         * @brief Indica cuantos nodos se han creado.
         * @return Cantidad de nodos.
         */
        int obtenerCantidad() const;

    private:
        Nodo** nodos_;    // Arreglo dinamico con las direcciones de todos los nodos
        int capacidad_;   // Cuantos nodos caben en nodos_
        int cantidad_;    // Cuantos nodos hay

        /// Duplica el tamano del arreglo cuando se llena.
        void duplicarCapacidad();
};

#endif