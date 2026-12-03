/**
 * @file RegistroNodos.h
 * @brief Definición de la clase RegistroNodos para gestionar el ciclo de vida de los nodos.
 */

#ifndef REGISTRONODOS_H
#define REGISTRONODOS_H

#include "Nodo.h"

/**
 * @brief Fábrica y propietario único de los objetos @c Nodo creados en la búsqueda.
 *
 * Durante la búsqueda A* se instancian numerosos @c Nodo con @c new, mientras
 * otras estructuras (como @c Monticulo o @c PilaNodos) solo conservan punteros
 * no propietarios. Esta clase centraliza la creación y garantiza que todos los
 * nodos creados se destruyan sin fugas de memoria al finalizar el registro.
 */
class RegistroNodos {
public:
    /**
     * @brief Crea un registro vacío con capacidad inicial para nodos.
     * @param capacidadInicial Cantidad inicial de punteros soportados (debe ser > 0;
     * por defecto @c 1024).
     * @throws std::invalid_argument Si @p capacidadInicial es menor o igual a 0.
     */
    explicit RegistroNodos(int capacidadInicial = 1024);

    /**
     * @brief Destruye cada @c Nodo registrado y libera el arreglo dinámico.
     */
    ~RegistroNodos();

    RegistroNodos(const RegistroNodos&) = delete;
    RegistroNodos& operator=(const RegistroNodos&) = delete;

    /**
     * @brief Crea un nuevo @c Nodo en el heap, lo registra y devuelve su puntero.
     * @param tablero Estado del tablero del nuevo nodo.
     * @param g Costo real acumulado desde el inicio (@c g >= 0).
     * @param h Estimación heurística hacia la meta (@c h >= 0).
     * @param padre Puntero al nodo predecesor (@c nullptr si es raíz).
     * @param movimiento Dirección del hueco que llevó a este estado.
     * @return Puntero al @c Nodo creado (propiedad administrada por el registro).
     * @throws std::invalid_argument Si @p g o @p h son negativos.
     */
    Nodo* crear(const Tablero& tablero, int g, int h, Nodo* padre, Tablero::Direccion movimiento);

    /**
     * @brief Obtiene la cantidad total de nodos creados hasta el momento.
     * @return Número de nodos almacenados en el registro.
     */
    int obtenerCantidad() const;

private:
    Nodo** nodos_; 
    int capacidad_; 
    int cantidad_; 

    /**
     * @brief Duplica la capacidad del arreglo dinámico de punteros a @c Nodo.
     */
    void duplicarCapacidad();
};

#endif