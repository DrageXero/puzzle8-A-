/**
 * @file Solucionador.h
 * @brief Definición de la clase base abstracta Solucionador para algoritmos de búsqueda.
 */

#ifndef SOLUCIONADOR_H
#define SOLUCIONADOR_H

#include "Solucion.h"
#include "Tablero.h"

/**
 * @brief Interfaz base polimórfica para algoritmos que resuelven el 8-puzzle.
 *
 * Define el contrato común que deben cumplir los solucionadores concretos
 * (como A*), permitiendo que la lógica de juego y la interfaz interactúen
 * con distintos algoritmos sin acoplarse a una implementación específica.
 */
class Solucionador {
public:
    /**
     * @brief Destructor virtual por defecto para borrar subclases desde la base.
     */
    virtual ~Solucionador() = default;

    /**
     * @brief Calcula la secuencia de movimientos desde @p inicio hasta @p meta.
     * @param inicio Estado inicial del tablero.
     * @param meta Estado objetivo del tablero.
     * @param[out] solucion Estructura donde se almacenan los movimientos resultantes
     * (queda vacía si no existe solución).
     * @return @c true si se encontró solución, @c false si no es alcanzable.
     */
    virtual bool resolver(const Tablero& inicio, const Tablero& meta, Solucion& solucion) = 0;

    /**
     * @brief Obtiene la cantidad de estados explorados en la última búsqueda.
     * @return Número de estados expandidos o visitados en la última ejecución.
     */
    virtual int obtenerEstadosExplorados() const = 0;

    /**
     * @brief Sugiere el siguiente movimiento del hueco para avanzar hacia @p meta.
     * @param actual Estado actual del tablero.
     * @param meta Estado objetivo del tablero.
     * @param[out] direccion Dirección sugerida para mover el hueco.
     * @return @c true si existe un siguiente paso sugerido, @c false si ya está
     * resuelto o no tiene solución.
     */
    bool sugerirJugada(const Tablero& actual, const Tablero& meta,
                       Tablero::Direccion& direccion);

    /**
     * @brief Calcula el índice (@c 0..8) de la ficha que se moverá hacia el hueco.
     * @param tablero Estado actual del tablero.
     * @param direccion Dirección en la que se desplazará el hueco.
     * @return Posición (@c 0..8) de la ficha adyacente que ocupará el lugar del hueco.
     * @throws std::invalid_argument Si @p direccion no es válida o no es posible en @p tablero.
     */
    static int obtenerPosicionFichaAMover(const Tablero& tablero,
                                          Tablero::Direccion direccion);
};

#endif