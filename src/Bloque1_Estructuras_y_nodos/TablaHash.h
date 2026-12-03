/**
 * @file TablaHash.h
 * @brief Definición de la clase TablaHash con resolución de colisiones por encadenamiento.
 */

#ifndef TABLAHASH_H
#define TABLAHASH_H

/**
 * @brief Tabla hash (asociación clave -> valor) mediante encadenamiento separado.
 *
 * Usa un arreglo dinámico de cubetas donde cada posición apunta a una lista
 * enlazada de colisiones. El índice se obtiene con aritmética modular
 * ajustada para claves negativas. En el proyecto permite localizar rápidamente
 * el identificador de un estado o vértice dentro del grafo.
 */
class TablaHash {
public:
    /**
     * @brief Crea una tabla hash vacía con el número de cubetas indicado.
     * @param tamano Cantidad de cubetas del arreglo (debe ser mayor que 0;
     * por defecto @c 181457).
     * @throws std::invalid_argument Si @p tamano es menor o igual a 0.
     */
    explicit TablaHash(int tamano = 181457);

    /**
     * @brief Libera todos los nodos de colisión y el arreglo de cubetas.
     */
    ~TablaHash();

    TablaHash(const TablaHash&) = delete;
    TablaHash& operator=(const TablaHash&) = delete;

    /**
     * @brief Inserta un par clave-valor si la clave aún no existe en la tabla.
     * @param clave Clave numérica que identifica al elemento.
     * @param valor Valor entero no negativo asociado a la clave (por defecto @c 0).
     * @return @c true si se insertó el nuevo par, @c false si la clave ya existía.
     * @throws std::invalid_argument Si @p valor es negativo.
     */
    bool insertar(long clave, int valor = 0);

    /**
     * @brief Indica si una clave está registrada en la tabla.
     * @param clave Clave a consultar.
     * @return @c true si existe, @c false en caso contrario.
     */
    bool contiene(long clave) const;

    /**
     * @brief Obtiene el valor asociado a una clave registrada.
     * @param clave Clave a consultar.
     * @return Valor asociado a @p clave, o @c -1 si no existe.
     */
    int buscar(long clave) const;

    /**
     * @brief Obtiene la cantidad total de pares clave-valor almacenados.
     * @return Número de elementos insertados.
     */
    int obtenerCantidad() const;

private:
    /**
     * @brief Nodo de la lista enlazada de colisiones en una cubeta.
     */
    struct NodoClave {
        long clave;         
        int valor;           
        NodoClave* siguiente; 
    };

    NodoClave** tabla_; 
    int tamano_;       
    int cantidad_;      

    /**
     * @brief Calcula el índice de cubeta válido para una clave.
     * @param clave Clave a mapear.
     * @return Índice en el rango @c [0, tamano_ - 1].
     */
    int calcularIndice(long clave) const;

    /**
     * @brief Localiza el nodo asociado a una clave dentro de su cubeta.
     * @param clave Clave a buscar.
     * @return Puntero al @c NodoClave encontrado, o @c nullptr si no está.
     */
    NodoClave* buscarNodo(long clave) const;
};

#endif