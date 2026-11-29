#include "Heuristica.h"
#include <cstdlib>

/**
 * @brief Calcula la distancia Manhattan total entre el tablero actual y la meta.
 * @param actual Tablero actual.
 * @param meta Tablero meta.
 * @return Suma de los pasos que le faltan a cada ficha para llegar a su posicion
 */

int HeuristicaManhattan::calcular(const Tablero& actual, const Tablero& meta) const
{
    int total = 0;

    for(int posicionActual = 0; posicionActual < Tablero::TOTAL_CASILLAS; posicionActual++)
    {
        int ficha = actual.obtenerValor(posicionActual);

        //llega a la ficha en la casilla 8 que es 0 
        if(ficha == 0)
        {
            continue;
        }

        int posicionMeta = 0;
        for(int j = 0; j < Tablero::TOTAL_CASILLAS; j++)
        {
            if(meta.obtenerValor(j) == ficha)
            {
                posicionMeta = j;
                break;
            }
        }

        int pasosFila = abs(posicionActual / Tablero::LADO - posicionMeta / Tablero::LADO);
        int pasosColumna = abs(posicionActual % Tablero::LADO - posicionMeta % Tablero::LADO);

        total += pasosFila + pasosColumna;
    }

    return total;
}