#include "Tablero.h"
#include <stdexcept>
#include <cstdlib>

/**
 * @brief Constructor por defecto: crea el tablero ya resuelto.
 *
 * Deja el tablero como 1 2 3 / 4 5 6 / 7 8 _ con el hueco (0) en la posicion 8.
 */
Tablero::Tablero(): casillas_{1, 2, 3, 4, 5, 6, 7, 8, 0}, posicionVacio_(8){}

/**
 * @brief Devuelve la posicion en la que se encuentra el hueco.
 * @return Posicion del hueco, de 0 a 8.
 */
int Tablero::obtenerPosicionVacio() const { return posicionVacio_; }

/**
 * @brief Compara este tablero con otro.
 * @param otro Tablero con el que se compara.
 * @return true si tienen los mismos numeros en las mismas posiciones.
 */
bool Tablero::operator==(const Tablero& otro) const
{
    for (int i = 0; i < TOTAL_CASILLAS; i++)
    {
        if (casillas_[i] != otro.casillas_[i])
        {
            return false;
        }
    }
    return true;
}

/**
 * @brief Verifica que los valores sean los numeros del 0 al 8 pero que no sean repetidos.
 *
 * Usamos un arreglos "vistos" para marcar cada numero que ya aparecio.
 *
 * @param valores Arreglo de 9 numeros a revisar.
 * @return true si es una configuracion valida, false si hay un numero
 *         fuera de rango o repetido.
 */
bool Tablero::esConfiguracionValida(const int (&valores)[TOTAL_CASILLAS])
{
    bool vistos[TOTAL_CASILLAS] = {false};  

    for (int i = 0; i < TOTAL_CASILLAS; i++)
    {
        int v = valores[i];
       if(v < 0 || v >= TOTAL_CASILLAS)
       {
            return false;
       }

       if (vistos[v])
       {
            return false;
       }

        vistos[v] = true;
    }

    return true;  
} 

/**
 * @brief Crea un tablero con los 9 valores dados.
 *
 * Primero valida los valores, luego los copia y por ultimo busca
 * la posicion del hueco es decir el 0.
 *
 * @param valores Los numeros del 0 al 8, en orden por filas.
 * @throw invalid_argument si los valores no son validos (0..8 sin repetir).
 */
Tablero::Tablero(const int (&valores)[TOTAL_CASILLAS])
{
    if (!esConfiguracionValida(valores))
    {
        throw invalid_argument("Configuracion Invalida: debe contener 0..8 sin repetir");
    }

    for (int i = 0; i < TOTAL_CASILLAS; i++)
    {
        casillas_[i] = valores[i];
        if (casillas_[i] == 0)
        {
            posicionVacio_ = i;
        }
    }
}

/**
 * @brief Devuelve el numero que hay en una posicion del tablero.
 * @param posicion Posicion del 0 al 8.
 * @return Devuelve el numero de la casilla, 0 si es el hueco.
 * @throw out_of_range si la posicion no esta entre 0 y 8.
 */
int Tablero::obtenerValor(int posicion) const
{
    if(posicion < 0 || posicion >= TOTAL_CASILLAS)
    {
        throw out_of_range("Posicion fuera del tablero: debe estar entre 0 y 8");
    }

    return casillas_[posicion];
}

/**
 * @brief Indica si el hueco puede moverse en una direccion sin salirse del tablero.
 * @param direccion Direccion a revisar.
 * @return Devuelve true si el movimiento es posible.
 */
bool Tablero::puedeMover(Direccion direccion) const
{
    int fila = posicionVacio_ / LADO;    
    int columna = posicionVacio_ % LADO;  

    switch (direccion)
    {
        case Direccion::ARRIBA:    return fila > 0;
        case Direccion::ABAJO:     return fila < LADO - 1;
        case Direccion::IZQUIERDA: return columna > 0;
        case Direccion::DERECHA:   return columna < LADO - 1;
    }

    return false; 
}

/**
 * @brief Mueve el hueco en una direccion (la ficha vecina ocupa su lugar).
 * @param direccion Direccion en la que va el hueco.
 * @return true si se movio, false si el movimiento no era posible.
 */
bool Tablero::mover(Direccion direccion)
{
    if (!puedeMover(direccion))
    {
        return false;   
    }

    int destino = posicionVacio_;

    switch (direccion)
    {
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
 * @brief Indica si la ficha de una posicion esta pegada al hueco (sin diagonales).
 *
 * Esta pegada si la suma de pasos en filas y en columnas es exactamente 1.
 *
 * @param posicion Posicion de la ficha, del 0 al 8.
 * @return true si esta arriba, abajo, a la izquierda o a la derecha del hueco.
 */
bool Tablero::esAdyacenteAlVacio(int posicion) const
{
    if(posicion < 0 || posicion >= TOTAL_CASILLAS)
    {
        return false;
    }

    int filaFicha = posicion / LADO;
    int columnaFicha = posicion % LADO;

    int filaVacio = posicionVacio_ / LADO;
    int columnaVacio = posicionVacio_ % LADO;

    int pasos = abs(filaFicha - filaVacio) + abs(columnaFicha - columnaVacio);

    return pasos == 1;

}

/**
 * @brief Mueve la ficha que se toco hacia el hueco, siempre y cuando esta pegada a el.
 * @param posicion Posicion de la ficha tocada del 0 al 8.
 * @return true si la ficha se movio, false si no estaba pegada al hueco.
 */
bool Tablero::moverFichaEnPosicionMouse(int posicion) 
{
    if(!esAdyacenteAlVacio(posicion))
    {
        return false;
    }

    casillas_[posicionVacio_] = casillas_[posicion];
    casillas_[posicion] = 0;
    posicionVacio_ = posicion;

    return true;
}

string Tablero::aTexto() const 
{
    string texto;

    for(int i = 0; i < TOTAL_CASILLAS; i++)
    {
        if(casillas_[i] == 0)
        {
            texto += '_';
        }
        else
        {
            texto += to_string(casillas_[i]);
        }

        if(i % LADO == LADO - 1)
        {
            texto += '\n';
        }
        else
        {
            texto += ' ';
        }
    }

    return texto;
}

/**
 * @brief Convierte el tablero en un numero pegando sus 9 digitos.
 * @return Numero que identifica al tablero.
 */
long Tablero::obtenerClave() const
{
    long clave = 0;

    for (int i = 0; i < TOTAL_CASILLAS; i++)
    {
        clave = clave * 10 + casillas_[i];   // agrega un digito a la derecha
    }

    return clave;
}

/**
 * @brief Cuenta las inversiones del tablero (sin contar el hueco).
 * @return Numero de inversiones.
 */
int Tablero::contarInversiones() const
{
    int inversiones = 0;

    for (int i = 0; i < TOTAL_CASILLAS; i++)
    {
        if (casillas_[i] == 0)
        {
            continue;   // el hueco no cuenta
        }

        for (int j = i + 1; j < TOTAL_CASILLAS; j++)
        {
            // una inversion: la ficha de la izquierda es mayor que una de su derecha
            if (casillas_[j] != 0 && casillas_[i] > casillas_[j])
            {
                inversiones++;
            }
        }
    }

    return inversiones;
}

/**
 * @brief Indica si este tablero puede transformarse en la meta con movimientos.
 * @param meta Tablero al que se quiere llegar.
 * @return true si los dos tableros tienen la misma paridad de inversiones.
 */
bool Tablero::puedeLlegarA(const Tablero& meta) const
{
    return contarInversiones() % 2 == meta.contarInversiones() % 2;
}