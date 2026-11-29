#include "PilaNodos.h"
#include <stdexcept>
using namespace std;

/// Crea una pila vacia: el tope no apunta a nada.
PilaNodos::PilaNodos()
{
    tope_ = nullptr;
    cantidad_ = 0;
}

/// Recorre la lista borrando cada elemento. Los nodos apuntados no se borran aqui.
PilaNodos::~PilaNodos()
{
    while (tope_ != nullptr)
    {
        ElementoPila* siguiente = tope_->siguiente;   // se guarda antes de borrar
        delete tope_;
        tope_ = siguiente;
    }
}

/**
 * @brief Pone un nodo en el tope de la pila.
 * @param nodo Nodo a apilar.
 * @throw invalid_argument si el puntero es nulo.
 */
void PilaNodos::apilar(Nodo* nodo)
{
    if (nodo == nullptr)
    {
        throw invalid_argument("No se puede apilar un nodo nulo");
    }

    ElementoPila* nuevo = new ElementoPila;
    nuevo->dato = nodo;
    nuevo->siguiente = tope_;   // el nuevo apunta al que era el tope
    tope_ = nuevo;              // y ahora el nuevo es el tope
    cantidad_++;
}

/**
 * @brief Saca y devuelve el nodo del tope.
 * @return Puntero al nodo que estaba en el tope.
 * @throw underflow_error si la pila esta vacia.
 */
Nodo* PilaNodos::desapilar()
{
    if (tope_ == nullptr)
    {
        throw underflow_error("La pila esta vacia");
    }

    ElementoPila* viejo = tope_;
    Nodo* dato = viejo->dato;   // se guarda el dato antes de borrar el elemento
    tope_ = viejo->siguiente;   // el tope pasa al de abajo
    delete viejo;
    cantidad_--;

    return dato;
}

/**
 * @brief Devuelve el nodo del tope sin sacarlo.
 * @return Puntero al nodo del tope.
 * @throw underflow_error si la pila esta vacia.
 */
Nodo* PilaNodos::obtenerTope() const
{
    if (tope_ == nullptr)
    {
        throw underflow_error("La pila esta vacia");
    }
    return tope_->dato;
}

/**
 * @brief Indica si la pila no tiene nodos.
 * @return true si esta vacia.
 */
bool PilaNodos::estaVacia() const { return tope_ == nullptr; }

/**
 * @brief Indica cuantos nodos hay en la pila.
 * @return Cantidad de nodos apilados.
 */
int PilaNodos::obtenerCantidad() const { return cantidad_; }