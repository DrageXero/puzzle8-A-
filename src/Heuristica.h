#ifndef HEURISTICA_H
#define HEURISTICA_H
#include "Tablero.h"

/**
 * @brief estima cuantos movimientos faltan para llegar a la meta.
 */

class Heuristica
{
    public:
        virtual ~Heuristica(){}
     
        /**
         * @brief Calcula la estimacion h(n) entre un tablero y la meta.
         * @param actual Tablero actual.
         * @param meta Tablero objetivo.
         * @return Estimacion de movimientos restantes
         */

         virtual int calcular(const Tablero& actual, const Tablero& meta) const = 0;
};


/**
 * @brief Calcula la Heuristica de distancia Manhattan
 *        
*/
class HeuristicaManhattan : public Heuristica
{
    public:
        int calcular(const Tablero& actual, const Tablero& meta) const override;
};

#endif