#include <iostream>
#include "SolucionadorAEstrella.h"

using namespace std;

static const char* nombreDireccion(Tablero::Direccion d)
{
    switch (d)
    {
        case Tablero::Direccion::ARRIBA:    return "ARRIBA";
        case Tablero::Direccion::ABAJO:     return "ABAJO";
        case Tablero::Direccion::IZQUIERDA: return "IZQUIERDA";
        case Tablero::Direccion::DERECHA:   return "DERECHA";
    }
    return "?";
}

static void probar(const string& titulo, const Tablero& actual, const Tablero& meta,
                   SolucionadorAEstrella& solucionador)
{
    Tablero::Direccion d;
    cout << titulo << "\n" << actual.aTexto();
    if (solucionador.sugerirJugada(actual, meta, d))
    {
        cout << "Sugerencia: " << nombreDireccion(d)
             << " (ficha en posicion "
             << Solucionador::obtenerPosicionFichaAMover(actual, d) << ")\n\n";
    }
    else
    {
        cout << "Sin sugerencia\n\n";
    }
}

int main()
{
    HeuristicaManhattan heuristica;         
    SolucionadorAEstrella solucionador(heuristica);
    Tablero meta;

    int valoresCercano[9] = {1, 2, 3, 4, 0, 6, 7, 5, 8};
    int valoresImposible[9] = {2, 1, 3, 4, 5, 6, 7, 8, 0};
    Tablero cercano(valoresCercano);
    Tablero imposible(valoresImposible);

    probar("1) Dos movimientos de la meta", cercano, meta, solucionador);
    probar("2) Ya resuelto", meta, meta, solucionador);
    probar("3) Sin solucion", imposible, meta, solucionador);
    return 0;
}