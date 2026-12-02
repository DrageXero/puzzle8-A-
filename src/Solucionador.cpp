#include "Solucionador.h"

bool Solucionador::sugerirJugada(const Tablero& actual, const Tablero& meta,
                                 Tablero::Direccion& direccion)
{
    if (actual == meta)
    {
        return false;
    }

    Solucion solucion;
    if (!resolver(actual, meta, solucion))
    {
        return false;
    }

    if (solucion.obtenerCantidad() == 0)
    {
        return false;
    }

    direccion = solucion.obtenerMovimiento(0);
    return true;
}

int Solucionador::obtenerPosicionFichaAMover(const Tablero& tablero,
                                             Tablero::Direccion direccion)
{
    int posicion = tablero.obtenerPosicionVacio();

    switch (direccion)
    {
        case Tablero::Direccion::ARRIBA:    return posicion - Tablero::LADO;
        case Tablero::Direccion::ABAJO:     return posicion + Tablero::LADO;
        case Tablero::Direccion::IZQUIERDA: return posicion - 1;
        case Tablero::Direccion::DERECHA:   return posicion + 1;
    }
    return posicion;
}