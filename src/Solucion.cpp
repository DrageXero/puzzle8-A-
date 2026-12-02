#include "Solucion.h"
#include <stdexcept>
using namespace std;

/// Crea una solucion vacia: no hay arreglo ni movimientos.
Solucion::Solucion()
{
    movimientos_ = nullptr;
    cantidad_ = 0;
}

/// Libera el arreglo de movimientos.
Solucion::~Solucion()
{
    delete[] movimientos_;
}

/**
 * @brief Reemplaza los movimientos guardados por una copia de los recibidos.
 * @param movimientos Arreglo con los movimientos, en orden.
 * @param cantidad Cuantos movimientos tiene el arreglo (0 o mas).
 * @throw invalid_argument si la cantidad es negativa, o si es mayor que 0 y el arreglo es nulo.
 */
void Solucion::guardar(const Tablero::Direccion* movimientos, int cantidad)
{
    if (cantidad < 0 || (cantidad > 0 && movimientos == nullptr))
    {
        throw invalid_argument("Movimientos invalidos para guardar en la solucion");
    }

    limpiar();   // primero se libera lo anterior

    if (cantidad > 0)
    {
        movimientos_ = new Tablero::Direccion[cantidad];
        for (int i = 0; i < cantidad; i++)
        {
            movimientos_[i] = movimientos[i];
        }
    }
    cantidad_ = cantidad;
}

/// Libera el arreglo y deja la solucion sin movimientos.
void Solucion::limpiar()
{
    delete[] movimientos_;
    movimientos_ = nullptr;
    cantidad_ = 0;
}

/**
 * @brief Indica cuantos movimientos tiene la solucion.
 * @return Cantidad de movimientos.
 */
int Solucion::obtenerCantidad() const { return cantidad_; }

/**
 * @brief Devuelve el movimiento de una posicion de la solucion.
 * @param posicion Posicion del movimiento (0 es el primero).
 * @return La direccion en que se mueve el hueco.
 * @throw out_of_range si la posicion no existe.
 */
Tablero::Direccion Solucion::obtenerMovimiento(int posicion) const
{
    if (posicion < 0 || posicion >= cantidad_)
    {
        throw out_of_range("La solucion no tiene ese movimiento");
    }
    return movimientos_[posicion];
}