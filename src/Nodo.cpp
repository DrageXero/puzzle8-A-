#include "Nodo.h"

/**
 * @brief Crea un nodo guardando todos sus datos.
 * @param tablero Estado del tablero.
 * @param g Movimientos hechos.
 * @param h Estimacion de lo que falta.
 * @param padre Nodo anterior (nullptr si es el inicial).
 * @param movimiento Direccion que llevo a este estado.
 */
Nodo::Nodo(const Tablero& tablero, int g, int h, Nodo* padre, Tablero::Direccion movimiento)
    : tablero_(tablero), g_(g), h_(h), padre_(padre), movimiento_(movimiento){}

/// Devuelve el tablero de este nodo.
const Tablero& Nodo::obtenerTablero() const { return tablero_; }

/// Devuelve g: los movimientos hechos hasta llegar aqui.
int Nodo::obtenerG() const { return g_; }

/// Devuelve h: la estimacion de lo que falta.
int Nodo::obtenerH() const { return h_; }

/// Devuelve f = g + h, la prioridad del nodo.
int Nodo::obtenerF() const { return g_ + h_; }

/// Devuelve el nodo padre (nullptr si es el inicial).
Nodo* Nodo::obtenerPadre() const { return padre_; }

/// Devuelve la direccion del hueco que llevo a este estado.
Tablero::Direccion Nodo::obtenerMovimiento() const { return movimiento_; }

/// Un nodo es raiz si no tiene padre.
bool Nodo::esRaiz() const { return padre_ == nullptr; }