/**
 * @file Tablero.h
 * @brief Definición de la clase Tablero para representar estados del 8-puzzle.
 */

#ifndef TABLERO_H
#define TABLERO_H

#include <string>

/**
 * @brief Representa un tablero de 3x3 del juego 8-puzzle.
 *
 * Contiene las fichas del @c 1 al @c 8 y el espacio vacío representado con @c 0.
 * Los índices de casillas se numeran por filas del @c 0 al @c 8:
 * @code
 * 0 1 2
 * 3 4 5
 * 6 7 8
 * @endcode
 */
class Tablero {
public:
    static constexpr int LADO = 3;          
    static constexpr int TOTAL_CASILLAS = 9; 

    /**
     * @brief Direcciones posibles en las que puede desplazarse el espacio vacío (0).
     */
    enum class Direccion {
        ARRIBA,
        ABAJO,
        IZQUIERDA,
        DERECHA
    };

    /**
     * @brief Crea el tablero resuelto por defecto (@c 1..8 con el @c 0 en la posición @c 8).
     */
    Tablero();

    /**
     * @brief Crea un tablero a partir de una configuración de 9 valores.
     * @param valores Arreglo con los números del @c 0 al @c 8 sin repetir, en orden por filas.
     * @throws std::invalid_argument Si @p valores no es una configuración válida.
     */
    explicit Tablero(const int (&valores)[TOTAL_CASILLAS]);

    /**
     * @brief Verifica que el arreglo contenga exactamente los valores @c 0..8 sin repetir.
     * @param valores Arreglo de 9 enteros a validar.
     * @return @c true si es una configuración válida, @c false en caso contrario.
     */
    static bool esConfiguracionValida(const int (&valores)[TOTAL_CASILLAS]);

    /**
     * @brief Devuelve el valor almacenado en la casilla indicada.
     * @param posicion Índice de la casilla en el rango @c [0, 8].
     * @return Valor de la casilla (@c 0 si corresponde al espacio vacío).
     * @throws std::out_of_range Si @p posicion está fuera del rango @c [0, 8].
     */
    int obtenerValor(int posicion) const;

    /**
     * @brief Codifica el tablero en un entero concatenando sus 9 dígitos.
     * @return Clave numérica del tablero (el estado resuelto es @c 123456780).
     */
    long obtenerClave() const;

    /**
     * @brief Cuenta el número de inversiones del tablero sin considerar el hueco (@c 0).
     * @return Cantidad de pares de fichas fuera de orden al leer por filas.
     */
    int contarInversiones() const;

    /**
     * @brief Indica si este estado puede alcanzar @p meta mediante movimientos válidos.
     * @param meta Tablero objetivo a alcanzar.
     * @return @c true si ambos tableros tienen la misma paridad de inversiones.
     */
    bool puedeLlegarA(const Tablero& meta) const;

    /**
     * @brief Devuelve la posición actual del espacio vacío (@c 0).
     * @return Índice del hueco en el rango @c [0, 8].
     */
    int obtenerPosicionVacio() const;

    /**
     * @brief Indica si el espacio vacío puede desplazarse en @p direccion.
     * @param direccion Dirección a comprobar.
     * @return @c true si el movimiento es válido, @c false en caso contrario.
     */
    bool puedeMover(Direccion direccion) const;

    /**
     * @brief Mueve el espacio vacío en @p direccion intercambiándolo con la ficha adyacente.
     * @param direccion Dirección del movimiento del hueco.
     * @return @c true si se realizó el movimiento, @c false si no era posible.
     */
    bool mover(Direccion direccion);

    /**
     * @brief Indica si la ficha en @p posicion es ortogonalmente adyacente al hueco.
     * @param posicion Índice de la ficha en @c [0, 8].
     * @return @c true si está arriba, abajo, izquierda o derecha del hueco.
     */
    bool esAdyacenteAlVacio(int posicion) const;

    /**
     * @brief Desplaza la ficha en @p posicion hacia el hueco si está adyacente a él.
     * @param posicion Índice de la ficha seleccionada en @c [0, 8].
     * @return @c true si la ficha se movió, @c false si no estaba adyacente al hueco.
     * @throws std::out_of_range Si @p posicion está fuera del rango @c [0, 8].
     */
    bool moverFichaEnPosicionMouse(int posicion);

    /**
     * @brief Compara dos tableros casilla por casilla.
     * @param otro Tablero con el que se compara.
     * @return @c true si tienen exactamente los mismos valores en las mismas posiciones.
     */
    bool operator==(const Tablero& otro) const;

    /**
     * @brief Convierte el tablero en una representación de texto de 3x3 (con @c '_' para el @c 0).
     * @return Cadena formateada por filas.
     */
    std::string aTexto() const;

private:
    int casillas_[TOTAL_CASILLAS]; 
    int posicionVacio_;            
};

#endif