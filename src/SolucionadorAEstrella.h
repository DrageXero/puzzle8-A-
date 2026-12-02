#ifndef SOLUCIONADORAESTRELLA_H
#define SOLUCIONADORAESTRELLA_H

#include "Solucionador.h"
#include "Heuristica.h"
#include "Nodo.h"

/**
 * @brief Resuelve el 8-puzzle con el algoritmo A*.
 *
 * Usa un monticulo de minimos como lista de pendientes (siempre sale el nodo de
 * menor f = g + h), un grafo de estados que recuerda los tableros descubiertos y
 * explorados, y una pila para ordenar el camino final. La heuristica se recibe
 * como parametro, asi que sirve cualquiera que herede de Heuristica.
 */
class SolucionadorAEstrella : public Solucionador
{
    public:
        /**
         * @brief Crea el solucionador con la heuristica que usara.
         * @param heuristica Heuristica para calcular h (debe existir mientras se use el solucionador).
         */
        explicit SolucionadorAEstrella(const Heuristica& heuristica);

        /**
         * @brief Busca el camino mas corto de inicio a meta con A*.
         * @param inicio Tablero de partida.
         * @param meta Tablero que se quiere alcanzar.
         * @param solucion Aqui se guardan los movimientos en orden.
         * @return true si hay solucion; false si el inicio no puede llegar a la meta.
         */
        bool resolver(const Tablero& inicio, const Tablero& meta, Solucion& solucion) override;

        /**
         * @brief Indica cuantos estados se expandieron en la ultima busqueda.
         * @return Cantidad de estados explorados.
         */
        int obtenerEstadosExplorados() const override;

    private:
        const Heuristica& heuristica_;   // Heuristica usada para calcular h
        int estadosExplorados_;          // Estados expandidos en la ultima busqueda

        /**
         * @brief Arma la lista de movimientos siguiendo los padres desde la meta.
         * @param nodoMeta Nodo en el que se llego a la meta.
         * @param solucion Aqui se guardan los movimientos, del inicio a la meta.
         */
        void reconstruirCamino(Nodo* nodoMeta, Solucion& solucion) const;
};

#endif