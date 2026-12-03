/**
 * @file Monticulo.h
 * @brief Definición de la clase Monticulo (montículo de mínimos) para nodos de búsqueda.
 */

#ifndef MONTICULO_H
#define MONTICULO_H

#include "Nodo.h"

/**
 * @brief Montículo de mínimos (cola de prioridad) basado en arreglo dinámico.
 *
 * Representa un árbol binario casi completo donde el padre de @c i está en
 * @c (i - 1) / 2 y sus hijos en @c 2*i + 1 y @c 2*i + 2. En la raíz (@c 0)
 * se mantiene el @c Nodo con menor costo @c f = g + h (y menor @c h en empate).
 * El montículo no posee los objetos @c Nodo; únicamente almacena sus punteros.
 */
class Monticulo {
public:
    /**
     * @brief Crea un montículo vacío con capacidad inicial dada.
     * @param capacidadInicial Capacidad inicial del arreglo (debe ser mayor que 0).
     * @throws std::invalid_argument Si @p capacidadInicial es menor o igual a 0.
     */
    explicit Monticulo(int capacidadInicial = 16);

    /**
     * @brief Libera el arreglo dinámico interno de punteros.
     */
    ~Monticulo();

    Monticulo(const Monticulo&) = delete;
    Monticulo& operator=(const Monticulo&) = delete;

    /**
     * @brief Inserta un nodo y restaura la propiedad de montículo hacia arriba.
     * @param nodo Puntero no nulo al nodo a insertar.
     * @throws std::invalid_argument Si @p nodo es @c nullptr.
     */
    void insertar(Nodo* nodo);

    /**
     * @brief Consulta el nodo de mayor prioridad sin extraerlo.
     * @return Puntero al nodo en la raíz.
     * @throws std::underflow_error Si el montículo está vacío.
     */
    Nodo* obtenerMinimo() const;

    /**
     * @brief Extrae y devuelve el nodo de mayor prioridad.
     * @return Puntero al nodo que ocupaba la raíz.
     * @throws std::underflow_error Si el montículo está vacío.
     */
    Nodo* extraerMinimo();

    /**
     * @brief Indica si el montículo no contiene elementos.
     * @return @c true si está vacío, @c false en caso contrario.
     */
    bool estaVacio() const;

    /**
     * @brief Obtiene la cantidad actual de nodos en el montículo.
     * @return Número de elementos almacenados.
     */
    int obtenerCantidad() const;

private:
    Nodo** datos_;  ///< Arreglo dinámico de punteros a Nodo.
    int capacidad_; ///< Capacidad máxima actual del arreglo.
    int cantidad_;  ///< Cantidad actual de elementos en el montículo.

    /**
     * @brief Compara dos nodos para determinar cuál tiene mayor prioridad.
     * @param a Primer nodo a comparar.
     * @param b Segundo nodo a comparar.
     * @return @c true si @p a debe ir antes que @p b.
     * @throws std::invalid_argument Si @p a o @p b es @c nullptr.
     */
    static bool tienePrioridad(const Nodo* a, const Nodo* b);

    /**
     * @brief Intercambia los punteros almacenados en dos índices del arreglo.
     * @param i Primer índice.
     * @param j Segundo índice.
     * @throws std::out_of_range Si @p i o @p j están fuera del rango válido.
     */
    void intercambiar(int i, int j);

    /**
     * @brief Sube el elemento en @p indice hasta restaurar el orden del montículo.
     * @param indice Posición inicial del elemento a subir.
     * @throws std::out_of_range Si @p indice es inválido.
     */
    void subir(int indice);

    /**
     * @brief Baja el elemento en @p indice hasta restaurar el orden del montículo.
     * @param indice Posición inicial del elemento a bajar.
     * @throws std::out_of_range Si @p indice es inválido.
     */
    void bajar(int indice);

    /**
     * @brief Duplica la capacidad del arreglo dinámico conservando los elementos.
     */
    void duplicarCapacidad();
};

#endif