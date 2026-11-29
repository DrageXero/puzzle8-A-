#ifndef TABLAHASH_H
#define TABLAHASH_H

/**
 * @brief Tabla hash (diccionario) de claves enteras con direccionamiento enlazado.
 *
 * Es un arreglo dinamico de listas enlazadas. La posicion de una clave se calcula
 * con aritmetica modular (clave % tamano) y las claves que caen en la misma
 * posicion (colisiones) se guardan en la misma lista enlazada.
 * Cada clave puede llevar asociado un valor entero (un diccionario clave -> valor).
 * En el proyecto sirve para encontrar rapido el vertice de un tablero en el grafo.
 */
class TablaHash
{
    public:
        /**
         * @brief Crea una tabla vacia.
         * @param tamano Numero de posiciones del arreglo (mayor que 0, mejor si es primo).
         * @throw invalid_argument si el tamano no es mayor que 0.
         */
        explicit TablaHash(int tamano = 181457);

        /// Libera todas las listas y el arreglo.
        ~TablaHash();

        /// Una tabla no se copia, para evitar liberar dos veces la misma memoria.
        TablaHash(const TablaHash&) = delete;
        TablaHash& operator=(const TablaHash&) = delete;

        /**
         * @brief Inserta una clave con su valor si todavia no estaba.
         * @param clave Numero que identifica al elemento.
         * @param valor Numero asociado a la clave (no negativo; por defecto 0).
         * @return true si se inserto, false si la clave ya existia.
         */
        bool insertar(long clave, int valor = 0);

        /**
         * @brief Busca una clave en la tabla.
         * @param clave Numero a buscar.
         * @return true si la clave esta guardada.
         */
        bool contiene(long clave) const;

        /**
         * @brief Devuelve el valor asociado a una clave.
         * @param clave Numero a buscar.
         * @return El valor guardado, o -1 si la clave no esta.
         */
        int buscar(long clave) const;

        /**
         * @brief Indica cuantas claves hay guardadas.
         * @return Cantidad de claves.
         */
        int obtenerCantidad() const;

    private:
        /// Un elemento de una lista enlazada: una clave, su valor y la direccion del siguiente.
        struct NodoClave
        {
            long clave;
            int valor;
            NodoClave* siguiente;
        };

        NodoClave** tabla_;   // Arreglo dinamico: cada posicion es el inicio de una lista
        int tamano_;          // Cuantas posiciones tiene el arreglo
        int cantidad_;        // Cuantas claves hay guardadas

        /**
         * @brief Funcion hash: calcula la posicion de una clave (aritmetica modular).
         * @param clave Clave a transformar.
         * @return Posicion entre 0 y tamano_ - 1.
         */
        int calcularIndice(long clave) const;

        /**
         * @brief Recorre la lista de la posicion de la clave buscando su nodo.
         * @param clave Numero a buscar.
         * @return Direccion del nodo, o nullptr si la clave no esta.
         */
        NodoClave* buscarNodo(long clave) const;
};

#endif