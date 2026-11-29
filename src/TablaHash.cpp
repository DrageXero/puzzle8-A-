#include "TablaHash.h"
#include <stdexcept>
using namespace std;

/**
 * @brief Crea una tabla vacia con tamano posiciones.
 * @param tamano Numero de posiciones del arreglo (mayor que 0).
 * @throw invalid_argument si el tamano no es mayor que 0.
 */
TablaHash::TablaHash(int tamano)
{
    if (tamano <= 0)
    {
        throw invalid_argument("El tamano de la tabla debe ser mayor que 0");
    }

    tamano_ = tamano;
    cantidad_ = 0;
    tabla_ = new NodoClave*[tamano_];

    for (int i = 0; i < tamano_; i++)
    {
        tabla_[i] = nullptr;   // al inicio todas las listas estan vacias
    }
}

/// Recorre cada lista borrando sus elementos y despues libera el arreglo.
TablaHash::~TablaHash()
{
    for (int i = 0; i < tamano_; i++)
    {
        NodoClave* actual = tabla_[i];
        while (actual != nullptr)
        {
            NodoClave* siguiente = actual->siguiente;   // se guarda antes de borrar
            delete actual;
            actual = siguiente;
        }
    }
    delete[] tabla_;
}

/**
 * @brief Calcula la posicion de una clave con aritmetica modular.
 * @param clave Clave a transformar.
 * @return Posicion entre 0 y tamano_ - 1.
 */
int TablaHash::calcularIndice(long clave) const
{
    long indice = clave % tamano_;
    if (indice < 0)
    {
        indice += tamano_;   // por si la clave fuera negativa
    }
    return static_cast<int>(indice);
}

/**
 * @brief Recorre la lista de la posicion de la clave buscando su nodo.
 * @param clave Numero a buscar.
 * @return Direccion del nodo, o nullptr si la clave no esta.
 */
TablaHash::NodoClave* TablaHash::buscarNodo(long clave) const
{
    NodoClave* actual = tabla_[calcularIndice(clave)];

    while (actual != nullptr)
    {
        if (actual->clave == clave)
        {
            return actual;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

/**
 * @brief Busca una clave en la tabla.
 * @param clave Numero a buscar.
 * @return true si la clave esta guardada.
 */
bool TablaHash::contiene(long clave) const
{
    return buscarNodo(clave) != nullptr;
}

/**
 * @brief Devuelve el valor asociado a una clave.
 * @param clave Numero a buscar.
 * @return El valor guardado, o -1 si la clave no esta.
 */
int TablaHash::buscar(long clave) const
{
    NodoClave* nodo = buscarNodo(clave);

    if (nodo == nullptr)
    {
        return -1;
    }
    return nodo->valor;
}

/**
 * @brief Inserta una clave con su valor al inicio de la lista de su posicion si no estaba.
 * @param clave Numero que identifica al elemento.
 * @param valor Numero asociado a la clave.
 * @return true si se inserto, false si la clave ya existia.
 */
bool TablaHash::insertar(long clave, int valor)
{
    if (contiene(clave))
    {
        return false;   // ya estaba: no se repite
    }

    int indice = calcularIndice(clave);

    NodoClave* nuevo = new NodoClave;
    nuevo->clave = clave;
    nuevo->valor = valor;
    nuevo->siguiente = tabla_[indice];   // el nuevo apunta al que era el primero
    tabla_[indice] = nuevo;              // y ahora el nuevo es el primero
    cantidad_++;

    return true;
}

/**
 * @brief Indica cuantas claves hay guardadas.
 * @return Cantidad de claves.
 */
int TablaHash::obtenerCantidad() const { return cantidad_; }