/**
 * @file Solucion.h
 * @brief Definición de la clase Solucion para almacenar la secuencia de movimientos resultante.
 */

#ifndef SOLUCION_H
#define SOLUCION_H

#include "Tablero.h"

/**
 * @brief Almacena la secuencia ordenada de movimientos para resolver un tablero.
 *
 * Mantiene una copia propia de los movimientos en un arreglo dinámico, en el
 * orden en que debe desplazarse el espacio vacío desde el estado inicial
 * hasta la meta. No admite copia ni asignación para evitar dobles liberaciones.
 */
class Solucion {
public:
    /**
     * @brief Crea una solución vacía sin movimientos.
     */
    Solucion();

    /**
     * @brief Libera la memoria del arreglo dinámico de movimientos.
     */
    ~Solucion();

    Solucion(const Solucion&) = delete;
    Solucion& operator=(const Solucion&) = delete;

    /**
     * @brief Reemplaza los movimientos actuales por una copia de @p movimientos.
     * @param movimientos Arreglo con los movimientos en orden de ejecución.
     * @param cantidad Número de movimientos en el arreglo (@c cantidad >= 0).
     * @throws std::invalid_argument Si @p cantidad es negativa, o si @p cantidad > 0
     * y @p movimientos es @c nullptr.
     */
    void guardar(const Tablero::Direccion* movimientos, int cantidad);

    /**
     * @brief Elimina todos los movimientos guardados y deja la solución vacía.
     */
    void limpiar();

    /**
     * @brief Obtiene la cantidad de movimientos almacenados.
     * @return Número de movimientos en la solución.
     */
    int obtenerCantidad() const;

    /**
     * @brief Devuelve el movimiento ubicado en @p posicion.
     * @param posicion Índice del movimiento (@c 0 corresponde al primer paso).
     * @return Dirección del hueco en esa posición.
     * @throws std::out_of_range Si @p posicion está fuera del rango válido.
     */
    Tablero::Direccion obtenerMovimiento(int posicion) const;

private:
    Tablero::Direccion* movimientos_; 
    int cantidad_;                    
};

#endif