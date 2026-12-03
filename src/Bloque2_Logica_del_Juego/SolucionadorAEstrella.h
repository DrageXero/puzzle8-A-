/**
 * @file SolucionadorAEstrella.h
 * @brief Definición de la clase SolucionadorAEstrella que implementa A* para el 8-puzzle.
 */

#ifndef SOLUCIONADORAESTRELLA_H
#define SOLUCIONADORAESTRELLA_H

#include "Heuristica.h"
#include "Nodo.h"
#include "Solucionador.h"

/**
 * @brief Implementa el algoritmo de búsqueda informada A* sobre el espacio de estados.
 *
 * Combina un montículo de mínimos para expandir siempre el nodo con menor
 * @c f = g + h, un grafo con tabla hash para registrar tableros descubiertos y
 * explorados, un registro centralizado para liberar todos los @c Nodo creados y
 * una pila para reconstruir el camino desde el inicio hasta la meta.
 */
class SolucionadorAEstrella : public Solucionador {
public:
    /**
     * @brief Construye el solucionador con la heurística a emplear.
     * @param heuristica Instancia de @c Heuristica para estimar @c h(n) (debe
     * permanecer válida durante el uso del solucionador).
     */
    explicit SolucionadorAEstrella(const Heuristica& heuristica);

    /**
     * @brief Busca una solución óptima desde @p inicio hasta @p meta usando A*.
     * @param inicio Estado inicial del tablero.
     * @param meta Estado objetivo del tablero.
     * @param[out] solucion Secuencia ordenada de movimientos si existe solución
     * (queda vacía si no es alcanzable).
     * @return @c true si se encontró solución, @c false si no existe camino.
     */
    bool resolver(const Tablero& inicio, const Tablero& meta, Solucion& solucion) override;

    /**
     * @brief Devuelve la cantidad de estados expandidos en la última búsqueda.
     * @return Número de nodos explorados en la última llamada a @c resolver().
     */
    int obtenerEstadosExplorados() const override;

private:
    const Heuristica& heuristica_;
    int estadosExplorados_;       

    /**
     * @brief Reconstruye la secuencia de movimientos desde el inicio hasta @p nodoMeta.
     * @param nodoMeta Nodo objetivo alcanzado en la búsqueda.
     * @param[out] solucion Estructura donde se guardan los movimientos en orden.
     * @throws std::invalid_argument Si @p nodoMeta es @c nullptr.
     * @throws std::underflow_error Si la pila de reconstrucción queda vacía inesperadamente.
     */
    void reconstruirCamino(Nodo* nodoMeta, Solucion& solucion) const;
};

#endif