/**
 * @file Tablero.cpp
 * @brief Implementación de la clase Tablero.
 */

#include "Tablero.h"
#include <cstdlib>
#include <stdexcept>

Tablero::Tablero() : casillas_{1, 2, 3, 4, 5, 6, 7, 8, 0}, posicionVacio_(8) {}

int Tablero::obtenerPosicionVacio() const {
    return posicionVacio_;
}

bool Tablero::operator==(const Tablero& otro) const {
    for (int i = 0; i < TOTAL_CASILLAS; i++) {
        if (casillas_[i] != otro.casillas_[i]) {
            return false;
        }
    }
    return true;
}

/**
 * @details Emplea un arreglo booleano @c vistos de tamaño @c TOTAL_CASILLAS para
 * comprobar que cada valor esté en @c [0, 8] y no aparezca más de una vez.
 */
bool Tablero::esConfiguracionValida(const int (&valores)[TOTAL_CASILLAS]) {
    bool vistos[TOTAL_CASILLAS] = {false};

    for (int i = 0; i < TOTAL_CASILLAS; i++) {
        int v = valores[i];
        if (v < 0 || v >= TOTAL_CASILLAS) {
            return false;
        }

        if (vistos[v]) {
            return false;
        }

        vistos[v] = true;
    }

    return true;
}

/**
 * @details Valida la configuración con @c esConfiguracionValida, copia los valores
 * y localiza la posición inicial del @c 0.
 */
Tablero::Tablero(const int (&valores)[TOTAL_CASILLAS]) {
    if (!esConfiguracionValida(valores)) {
        throw std::invalid_argument("Configuracion Invalida: debe contener 0..8 sin repetir");
    }

    for (int i = 0; i < TOTAL_CASILLAS; i++) {
        casillas_[i] = valores[i];
        if (casillas_[i] == 0) {
            posicionVacio_ = i;
        }
    }
}

int Tablero::obtenerValor(int posicion) const {
    if (posicion < 0 || posicion >= TOTAL_CASILLAS) {
        throw std::out_of_range("Posicion fuera del tablero: debe estar entre 0 y 8");
    }

    return casillas_[posicion];
}

bool Tablero::puedeMover(Direccion direccion) const {
    int fila = posicionVacio_ / LADO;
    int columna = posicionVacio_ % LADO;

    switch (direccion) {
        case Direccion::ARRIBA:    return fila > 0;
        case Direccion::ABAJO:     return fila < LADO - 1;
        case Direccion::IZQUIERDA: return columna > 0;
        case Direccion::DERECHA:   return columna < LADO - 1;
    }

    return false;
}

bool Tablero::mover(Direccion direccion) {
    if (!puedeMover(direccion)) {
        return false;
    }

    int destino = posicionVacio_;

    switch (direccion) {
        case Direccion::ARRIBA:    destino -= LADO; break;
        case Direccion::ABAJO:     destino += LADO; break;
        case Direccion::IZQUIERDA: destino -= 1;    break;
        case Direccion::DERECHA:   destino += 1;    break;
    }

    casillas_[posicionVacio_] = casillas_[destino];
    casillas_[destino] = 0;
    posicionVacio_ = destino;

    return true;
}

/**
 * @details Calcula la distancia Manhattan entre @p posicion y @c posicionVacio_;
 * son adyacentes sin diagonales si y solo si dicha distancia es igual a @c 1.
 */
bool Tablero::esAdyacenteAlVacio(int posicion) const {
    if (posicion < 0 || posicion >= TOTAL_CASILLAS) {
        return false;
    }

    int filaFicha = posicion / LADO;
    int columnaFicha = posicion % LADO;

    int filaVacio = posicionVacio_ / LADO;
    int columnaVacio = posicionVacio_ % LADO;

    int pasos = std::abs(filaFicha - filaVacio) + std::abs(columnaFicha - columnaVacio);

    return pasos == 1;
}

bool Tablero::moverFichaEnPosicionMouse(int posicion) {
    if (posicion < 0 || posicion >= TOTAL_CASILLAS) {
        throw std::out_of_range("Posicion fuera del tablero: debe estar entre 0 y 8");
    }

    if (!esAdyacenteAlVacio(posicion)) {
        return false;
    }

    casillas_[posicionVacio_] = casillas_[posicion];
    casillas_[posicion] = 0;
    posicionVacio_ = posicion;

    return true;
}

std::string Tablero::aTexto() const {
    std::string texto;

    for (int i = 0; i < TOTAL_CASILLAS; i++) {
        if (casillas_[i] == 0) {
            texto += '_';
        } else {
            texto += std::to_string(casillas_[i]);
        }

        if (i % LADO == LADO - 1) {
            texto += '\n';
        } else {
            texto += ' ';
        }
    }

    return texto;
}

long Tablero::obtenerClave() const {
    long clave = 0;

    for (int i = 0; i < TOTAL_CASILLAS; i++) {
        clave = clave * 10 + casillas_[i];
    }

    return clave;
}

/**
 * @details Recorre cada ficha distinta de @c 0 y cuenta cuántas fichas posteriores
 * distintas de @c 0 tienen un valor menor.
 */
int Tablero::contarInversiones() const {
    int inversiones = 0;

    for (int i = 0; i < TOTAL_CASILLAS; i++) {
        if (casillas_[i] == 0) {
            continue;
        }

        for (int j = i + 1; j < TOTAL_CASILLAS; j++) {
            if (casillas_[j] != 0 && casillas_[i] > casillas_[j]) {
                inversiones++;
            }
        }
    }

    return inversiones;
}

bool Tablero::puedeLlegarA(const Tablero& meta) const {
    return contarInversiones() % 2 == meta.contarInversiones() % 2;
}