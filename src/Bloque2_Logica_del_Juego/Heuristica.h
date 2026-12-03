/**
 * @file Heuristica.h
 * @brief Definición de la interfaz base Heuristica y la heurística de distancia Manhattan.
 */

#ifndef HEURISTICA_H
#define HEURISTICA_H

#include "Tablero.h"

/**
 * @brief Interfaz abstracta para estimar el costo restante desde un estado a la meta.
 */
class Heuristica {
public:
    /**
     * @brief Destructor virtual por defecto para liberación segura vía clase base.
     */
    virtual ~Heuristica() = default;

    /**
     * @brief Calcula la estimación heurística @c h(n) entre @p actual y @p meta.
     * @param actual Estado actual del tablero.
     * @param meta Estado objetivo del tablero.
     * @return Estimación de movimientos restantes hasta la meta.
     */
    virtual int calcular(const Tablero& actual, const Tablero& meta) const = 0;
};

/**
 * @brief Heurística admisible basada en la suma de distancias Manhattan de cada ficha.
 */
class HeuristicaManhattan : public Heuristica {
public:
    /**
     * @brief Calcula la distancia Manhattan total entre las fichas de @p actual y @p meta.
     * @param actual Estado actual del tablero.
     * @param meta Estado objetivo del tablero.
     * @return Suma de desplazamientos horizontales y verticales de cada ficha (sin contar el @c 0).
     * @throws std::logic_error Si alguna ficha de @p actual no existe en @p meta.
     */
    int calcular(const Tablero& actual, const Tablero& meta) const override;
};

#endif