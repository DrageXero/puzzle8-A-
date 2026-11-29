#ifndef PILANODOS_H
#define PILANODOS_H

#include "Nodo.h"

/**
 * @brief Pila (LIFO) de nodos de busqueda, hecha con una lista enlazada.
 *
 * El ultimo nodo apilado es el primero en salir. Se apila y se desapila siempre
 * por el inicio de la lista, asi que ambas operaciones son O(1).
 * En el proyecto sirve para invertir el camino: A* sigue los padres de la meta
 * hacia el inicio, los apila, y al desapilar salen del inicio hacia la meta.
 * La pila NO es duena de los nodos: solo guarda sus direcciones.
 */
class PilaNodos
{
    public:
        /// Crea una pila vacia.
        PilaNodos();

        /// Libera los elementos de la lista (los nodos apuntados no se borran).
        ~PilaNodos();

        /// Una pila no se copia, para evitar liberar dos veces la misma memoria.
        PilaNodos(const PilaNodos&) = delete;
        PilaNodos& operator=(const PilaNodos&) = delete;

        /**
         * @brief Pone un nodo en el tope de la pila.
         * @param nodo Nodo a apilar.
         * @throw invalid_argument si el puntero es nulo.
         */
        void apilar(Nodo* nodo);

        /**
         * @brief Saca y devuelve el nodo del tope.
         * @return Puntero al nodo que estaba en el tope.
         * @throw underflow_error si la pila esta vacia.
         */
        Nodo* desapilar();

        /**
         * @brief Devuelve el nodo del tope sin sacarlo.
         * @return Puntero al nodo del tope.
         * @throw underflow_error si la pila esta vacia.
         */
        Nodo* obtenerTope() const;

        /**
         * @brief Indica si la pila no tiene nodos.
         * @return true si esta vacia.
         */
        bool estaVacia() const;

        /**
         * @brief Indica cuantos nodos hay en la pila.
         * @return Cantidad de nodos apilados.
         */
        int obtenerCantidad() const;

    private:
        /// Un elemento de la lista: el nodo guardado y la direccion del elemento de abajo.
        struct ElementoPila
        {
            Nodo* dato;
            ElementoPila* siguiente;
        };

        ElementoPila* tope_;   // Primer elemento de la lista (el ultimo apilado)
        int cantidad_;         // Cuantos elementos hay
};

#endif