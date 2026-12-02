#include "RegistroNodos.h"
#include <stdexcept>
using namespace std;

/**
 * @brief Crea un registro vacio.
 * @param capacidadInicial Nodos que caben al inicio (mayor que 0).
 * @throw invalid_argument si la capacidad no es mayor que 0.
 */
RegistroNodos::RegistroNodos(int capacidadInicial)
{
    if (capacidadInicial <= 0)
    {
        throw invalid_argument("La capacidad del registro debe ser mayor que 0");
    }

    capacidad_ = capacidadInicial;
    cantidad_ = 0;
    nodos_ = new Nodo*[capacidad_];
}

/// Borra cada nodo creado y despues libera el arreglo.
RegistroNodos::~RegistroNodos()
{
    for (int i = 0; i < cantidad_; i++)
    {
        delete nodos_[i];
    }
    delete[] nodos_;
}

/// Crea un arreglo del doble de tamano, copia las direcciones y libera el viejo.
void RegistroNodos::duplicarCapacidad()
{
    int nuevaCapacidad = capacidad_ * 2;
    Nodo** nuevos = new Nodo*[nuevaCapacidad];

    for (int i = 0; i < cantidad_; i++)
    {
        nuevos[i] = nodos_[i];
    }

    delete[] nodos_;
    nodos_ = nuevos;
    capacidad_ = nuevaCapacidad;
}

/**
 * @brief Crea un nodo nuevo con new y lo guarda para borrarlo despues.
 * @param tablero Estado del tablero del nodo.
 * @param g Movimientos hechos desde el inicio.
 * @param h Estimacion de lo que falta.
 * @param padre Nodo del que viene (nullptr si es el inicial).
 * @param movimiento Direccion que llevo a este estado.
 * @return Puntero al nodo creado.
 */
Nodo* RegistroNodos::crear(const Tablero& tablero, int g, int h, Nodo* padre, Tablero::Direccion movimiento)
{
    if (cantidad_ == capacidad_)
    {
        duplicarCapacidad();
    }

    Nodo* nuevo = new Nodo(tablero, g, h, padre, movimiento);
    nodos_[cantidad_] = nuevo;
    cantidad_++;

    return nuevo;
}

/**
 * @brief Indica cuantos nodos se han creado.
 * @return Cantidad de nodos.
 */
int RegistroNodos::obtenerCantidad() const { return cantidad_; }