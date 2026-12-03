/**
 * @file PilaNodos.h
 * @brief Definición de la clase PilaNodos (estructura LIFO) para nodos de búsqueda.
 */

#ifndef PILANODOS_H
#define PILANODOS_H

#include "Nodo.h"

/**
 * @brief Pila (LIFO) de punteros a @c Nodo implementada con lista enlazada simple.
 *
 * Las operaciones @c apilar y @c desapilar operan sobre el tope en tiempo $O(1)$.
 * En el proyecto permite reconstruir el camino desde el estado inicial hasta la
 * meta siguiendo los enlaces de padre generados por A*. La pila no posee los
 * objetos @c Nodo; únicamente almacena sus direcciones.
 */
class PilaNodos {
public:
    /**
     * @brief Crea una pila vacía.
     */
    PilaNodos();

    /**
     * @brief Libera todos los nodos internos de la lista enlazada.
     *
     * No destruye los objetos @c Nodo apuntados.
     */
    ~PilaNodos();

    PilaNodos(const PilaNodos&) = delete;
    PilaNodos& operator=(const PilaNodos&) = delete;

    /**
     * @brief Apila un nodo en el tope de la pila.
     * @param nodo Puntero no nulo al @c Nodo a insertar.
     * @throws std::invalid_argument Si @p nodo es @c nullptr.
     */
    void apilar(Nodo* nodo);

    /**
     * @brief Extrae y devuelve el nodo ubicado en el tope de la pila.
     * @return Puntero al @c Nodo que estaba en el tope.
     * @throws std::underflow_error Si la pila está vacía.
     */
    Nodo* desapilar();

    /**
     * @brief Devuelve el nodo del tope sin retirarlo.
     * @return Puntero al @c Nodo en el tope.
     * @throws std::underflow_error Si la pila está vacía.
     */
    Nodo* obtenerTope() const;

    /**
     * @brief Indica si la pila no contiene elementos.
     * @return @c true si está vacía, @c false en caso contrario.
     */
    bool estaVacia() const;

    /**
     * @brief Obtiene la cantidad de elementos apilados.
     * @return Número actual de nodos en la pila.
     */
    int obtenerCantidad() const;

private:
    /**
     * @brief Enlace interno de la lista simplemente enlazada de la pila.
     */
    struct ElementoPila {
        Nodo* dato;              
        ElementoPila* siguiente; 
    };

    ElementoPila* tope_; 
    int cantidad_;       
};

#endif