#ifndef GRAFOESTADOS_H
#define GRAFOESTADOS_H

#include "Tablero.h"
#include "TablaHash.h"

/**
 * @brief Grafo dirigido de estados del 8-puzzle (lista de adyacencia).
 *
 * Cada vertice es un tablero distinto y cada arista es un movimiento que lleva de
 * un tablero a otro. Los vertices se guardan en un arreglo dinamico y las aristas
 * de cada vertice en una lista enlazada. Una tabla hash permite encontrar rapido
 * el vertice de un tablero, asi que el grafo tambien sirve para saber si un
 * tablero ya fue descubierto.
 */
class GrafoEstados
{
    public:
        /**
         * @brief Crea un grafo vacio.
         * @param capacidadInicial Vertices que caben al inicio (mayor que 0).
         * @throw invalid_argument si la capacidad no es mayor que 0.
         */
        explicit GrafoEstados(int capacidadInicial = 1024);

        /// Libera las listas de aristas y el arreglo de vertices.
        ~GrafoEstados();

        /// Un grafo no se copia, para evitar liberar dos veces la misma memoria.
        GrafoEstados(const GrafoEstados&) = delete;
        GrafoEstados& operator=(const GrafoEstados&) = delete;

        /**
         * @brief Agrega un tablero como vertice si todavia no estaba.
         * @param tablero Tablero a agregar.
         * @return Indice del vertice (el nuevo, o el que ya existia).
         */
        int agregarEstado(const Tablero& tablero);

        /**
         * @brief Indica si un tablero ya es un vertice del grafo.
         * @param tablero Tablero a buscar.
         * @return true si ya esta.
         */
        bool existeEstado(const Tablero& tablero) const;

        /**
         * @brief Busca el indice del vertice de un tablero.
         * @param tablero Tablero a buscar.
         * @return Indice del vertice, o -1 si no esta.
         */
        int obtenerIndice(const Tablero& tablero) const;

        /**
         * @brief Devuelve una copia del tablero de un vertice.
         * @param indice Indice del vertice.
         * @return El tablero guardado en ese vertice.
         * @throw out_of_range si el indice no existe.
         */
        Tablero obtenerTablero(int indice) const;

        /**
         * @brief Agrega una arista dirigida entre dos vertices.
         * @param origen Indice del vertice de salida.
         * @param destino Indice del vertice de llegada.
         * @param movimiento Direccion del hueco que lleva de origen a destino.
         * @return true si se agrego, false si esa arista ya existia.
         * @throw out_of_range si algun indice no existe.
         */
        bool agregarArista(int origen, int destino, Tablero::Direccion movimiento);

        /**
         * @brief Indica si existe una arista de origen a destino.
         * @param origen Indice del vertice de salida.
         * @param destino Indice del vertice de llegada.
         * @return true si existe.
         * @throw out_of_range si algun indice no existe.
         */
        bool tieneArista(int origen, int destino) const;

        /**
         * @brief Cuenta las aristas que salen de un vertice.
         * @param indice Indice del vertice.
         * @return Grado de salida del vertice.
         * @throw out_of_range si el indice no existe.
         */
        int obtenerGrado(int indice) const;

        /**
         * @brief Marca un vertice como explorado (A* ya expandio ese tablero).
         * @param indice Indice del vertice.
         * @throw out_of_range si el indice no existe.
         */
        void marcarExplorado(int indice);

        /**
         * @brief Indica si un vertice ya fue explorado.
         * @param indice Indice del vertice.
         * @return true si ya fue explorado.
         * @throw out_of_range si el indice no existe.
         */
        bool estaExplorado(int indice) const;

        /**
         * @brief Indica cuantos vertices tiene el grafo.
         * @return Cantidad de vertices.
         */
        int obtenerCantidadVertices() const;

        /**
         * @brief Indica cuantas aristas tiene el grafo.
         * @return Cantidad de aristas.
         */
        int obtenerCantidadAristas() const;

    private:
        /// Una arista: a que vertice llega, con que movimiento y cual es la siguiente de la lista.
        struct Arista
        {
            int destino;
            Tablero::Direccion movimiento;
            Arista* siguiente;
        };

        /// Un vertice: su tablero, el inicio de su lista de aristas y si ya fue explorado.
        struct Vertice
        {
            Tablero tablero;
            Arista* aristas;
            bool explorado;
        };
        
        Vertice* vertices_;       // Arreglo dinamico de vertices
        int capacidad_;           // Cuantos vertices caben
        int cantidadVertices_;    // Cuantos vertices hay
        int cantidadAristas_;     // Cuantas aristas hay
        TablaHash indices_;       // Diccionario: clave del tablero -> indice del vertice

        /// Lanza out_of_range si el indice no corresponde a un vertice existente.
        void validarIndice(int indice) const;

        /// Duplica el tamano del arreglo de vertices cuando se llena.
        void duplicarCapacidad();
};

#endif