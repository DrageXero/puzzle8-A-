/**
 * @file GrafoEstados.h
 * @brief Definición de la clase GrafoEstados para representar el espacio de estados del 8-puzzle.
 */

#ifndef GRAFOESTADOS_H
#define GRAFOESTADOS_H

#include "Tablero.h"
#include "TablaHash.h"

/**
 * @brief Grafo dirigido de estados implementado como lista de adyacencia con hash.
 *
 * Cada vértice representa un @c Tablero distinto y cada arista dirigida modela
 * una transición válida entre dos estados mediante un movimiento del hueco.
 * Los vértices se almacenan en un arreglo dinámico, las aristas de cada vértice
 * en una lista simplemente enlazada y una @c TablaHash asocia la clave de cada
 * tablero con su índice de vértice para consultas rápidas.
 */
class GrafoEstados {
public:
    /**
     * @brief Crea un grafo vacío con capacidad inicial para vértices.
     * @param capacidadInicial Cantidad inicial de vértices soportados (debe ser > 0;
     * por defecto @c 1024).
     * @throws std::invalid_argument Si @p capacidadInicial es menor o igual a 0.
     */
    explicit GrafoEstados(int capacidadInicial = 1024);

    /**
     * @brief Libera todas las listas de aristas y el arreglo dinámico de vértices.
     */
    ~GrafoEstados();

    GrafoEstados(const GrafoEstados&) = delete;
    GrafoEstados& operator=(const GrafoEstados&) = delete;

    /**
     * @brief Agrega un tablero como vértice si aún no existe en el grafo.
     * @param tablero Estado del tablero a registrar.
     * @return Índice del vértice nuevo o del vértice ya existente.
     */
    int agregarEstado(const Tablero& tablero);

    /**
     * @brief Indica si el tablero ya forma parte del grafo.
     * @param tablero Estado del tablero a consultar.
     * @return @c true si ya existe como vértice, @c false en caso contrario.
     */
    bool existeEstado(const Tablero& tablero) const;

    /**
     * @brief Busca el índice del vértice asociado a un tablero.
     * @param tablero Estado del tablero a buscar.
     * @return Índice del vértice, o @c -1 si no está registrado.
     */
    int obtenerIndice(const Tablero& tablero) const;

    /**
     * @brief Obtiene una copia del tablero guardado en un vértice.
     * @param indice Índice del vértice a consultar.
     * @return Copia del @c Tablero almacenado en @p indice.
     * @throws std::out_of_range Si @p indice está fuera del rango válido.
     */
    Tablero obtenerTablero(int indice) const;

    /**
     * @brief Agrega una arista dirigida entre dos vértices distintos.
     * @param origen Índice del vértice de partida.
     * @param destino Índice del vértice de llegada.
     * @param movimiento Dirección del hueco que transforma @p origen en @p destino.
     * @return @c true si se insertó la arista, @c false si ya existía.
     * @throws std::out_of_range Si @p origen o @p destino no existen.
     * @throws std::invalid_argument Si @p origen es igual a @p destino.
     */
    bool agregarArista(int origen, int destino, Tablero::Direccion movimiento);

    /**
     * @brief Indica si existe una arista dirigida de @p origen a @p destino.
     * @param origen Índice del vértice de partida.
     * @param destino Índice del vértice de llegada.
     * @return @c true si la arista existe, @c false en caso contrario.
     * @throws std::out_of_range Si @p origen o @p destino no existen.
     */
    bool tieneArista(int origen, int destino) const;

    /**
     * @brief Calcula el grado de salida de un vértice.
     * @param indice Índice del vértice a consultar.
     * @return Cantidad de aristas salientes desde @p indice.
     * @throws std::out_of_range Si @p indice no existe.
     */
    int obtenerGrado(int indice) const;

    /**
     * @brief Marca un vértice como explorado (expandido por la búsqueda).
     * @param indice Índice del vértice a marcar.
     * @throws std::out_of_range Si @p indice no existe.
     */
    void marcarExplorado(int indice);

    /**
     * @brief Indica si un vértice ya fue marcado como explorado.
     * @param indice Índice del vértice a consultar.
     * @return @c true si ya fue explorado, @c false en caso contrario.
     * @throws std::out_of_range Si @p indice no existe.
     */
    bool estaExplorado(int indice) const;

    /**
     * @brief Obtiene la cantidad total de vértices en el grafo.
     * @return Número de vértices registrados.
     */
    int obtenerCantidadVertices() const;

    /**
     * @brief Obtiene la cantidad total de aristas en el grafo.
     * @return Número de aristas registradas.
     */
    int obtenerCantidadAristas() const;

private:
    /**
     * @brief Nodo de la lista enlazada de aristas salientes de un vértice.
     */
    struct Arista {
        int destino;                  
        Tablero::Direccion movimiento; 
        Arista* siguiente;             
    };

    /**
     * @brief Representa un vértice del grafo junto con su lista de adyacencia.
     */
    struct Vertice {
        Tablero tablero;  
        Arista* aristas;  
        bool explorado;   
    };

    Vertice* vertices_;     
    int capacidad_;         
    int cantidadVertices_;  
    int cantidadAristas_;  
    TablaHash indices_;     

    /**
     * @brief Verifica que el índice de vértice esté en @c [0, cantidadVertices_ - 1].
     * @param indice Índice a validar.
     * @throws std::out_of_range Si @p indice es inválido.
     */
    void validarIndice(int indice) const;

    /**
     * @brief Duplica la capacidad del arreglo dinámico de vértices.
     */
    void duplicarCapacidad();
};

#endif