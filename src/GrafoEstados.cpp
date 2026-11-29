#include "GrafoEstados.h"
#include <stdexcept>
using namespace std;

/**
 * @brief Crea un grafo vacio con espacio para capacidadInicial vertices.
 * @param capacidadInicial Vertices que caben al inicio (mayor que 0).
 * @throw invalid_argument si la capacidad no es mayor que 0.
 */
GrafoEstados::GrafoEstados(int capacidadInicial)
{
    if (capacidadInicial <= 0)
    {
        throw invalid_argument("La capacidad del grafo debe ser mayor que 0");
    }

    capacidad_ = capacidadInicial;
    cantidadVertices_ = 0;
    cantidadAristas_ = 0;
    vertices_ = new Vertice[capacidad_];

    for (int i = 0; i < capacidad_; i++)
    {
        vertices_[i].aristas = nullptr;
        vertices_[i].explorado = false;
    }
}

/// Borra la lista de aristas de cada vertice y despues el arreglo de vertices.
GrafoEstados::~GrafoEstados()
{
    for (int i = 0; i < cantidadVertices_; i++)
    {
        Arista* actual = vertices_[i].aristas;
        while (actual != nullptr)
        {
            Arista* siguiente = actual->siguiente;   // se guarda antes de borrar
            delete actual;
            actual = siguiente;
        }
    }
    delete[] vertices_;
}

/**
 * @brief Lanza out_of_range si el indice no corresponde a un vertice existente.
 * @param indice Indice a revisar.
 * @throw out_of_range si el indice esta fuera de 0..cantidadVertices_-1.
 */
void GrafoEstados::validarIndice(int indice) const
{
    if (indice < 0 || indice >= cantidadVertices_)
    {
        throw out_of_range("El vertice no existe en el grafo");
    }
}

/// Crea un arreglo de vertices del doble de tamano, copia los vertices y libera el viejo.
void GrafoEstados::duplicarCapacidad()
{
    int nuevaCapacidad = capacidad_ * 2;
    Vertice* nuevos = new Vertice[nuevaCapacidad];

    for (int i = 0; i < cantidadVertices_; i++)
    {
        nuevos[i] = vertices_[i];   // copia el tablero y la direccion de la lista de aristas
    }
    for (int i = cantidadVertices_; i < nuevaCapacidad; i++)
    {
        nuevos[i].aristas = nullptr;
        nuevos[i].explorado = false;
    }

    delete[] vertices_;   // las aristas no se borran: ahora las usa el arreglo nuevo
    vertices_ = nuevos;
    capacidad_ = nuevaCapacidad;
}

/**
 * @brief Agrega un tablero como vertice si todavia no estaba.
 * @param tablero Tablero a agregar.
 * @return Indice del vertice (el nuevo, o el que ya existia).
 */
int GrafoEstados::agregarEstado(const Tablero& tablero)
{
    long clave = tablero.obtenerClave();
    int existente = indices_.buscar(clave);

    if (existente != -1)
    {
        return existente;   // ya era un vertice: no se duplica
    }

    if (cantidadVertices_ == capacidad_)
    {
        duplicarCapacidad();
    }

    int nuevo = cantidadVertices_;
    vertices_[nuevo].tablero = tablero;
    vertices_[nuevo].aristas = nullptr;
    vertices_[nuevo].explorado = false;
    indices_.insertar(clave, nuevo);   // se recuerda en que posicion quedo
    cantidadVertices_++;

    return nuevo;
}

/**
 * @brief Indica si un tablero ya es un vertice del grafo.
 * @param tablero Tablero a buscar.
 * @return true si ya esta.
 */
bool GrafoEstados::existeEstado(const Tablero& tablero) const
{
    return indices_.contiene(tablero.obtenerClave());
}

/**
 * @brief Busca el indice del vertice de un tablero.
 * @param tablero Tablero a buscar.
 * @return Indice del vertice, o -1 si no esta.
 */
int GrafoEstados::obtenerIndice(const Tablero& tablero) const
{
    return indices_.buscar(tablero.obtenerClave());
}

/**
 * @brief Devuelve una copia del tablero de un vertice.
 * @param indice Indice del vertice.
 * @return El tablero guardado en ese vertice.
 * @throw out_of_range si el indice no existe.
 */
Tablero GrafoEstados::obtenerTablero(int indice) const
{
    validarIndice(indice);
    return vertices_[indice].tablero;
}

/**
 * @brief Indica si existe una arista de origen a destino.
 * @param origen Indice del vertice de salida.
 * @param destino Indice del vertice de llegada.
 * @return true si existe.
 * @throw out_of_range si algun indice no existe.
 */
bool GrafoEstados::tieneArista(int origen, int destino) const
{
    validarIndice(origen);
    validarIndice(destino);

    Arista* actual = vertices_[origen].aristas;
    while (actual != nullptr)
    {
        if (actual->destino == destino)
        {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

/**
 * @brief Agrega una arista dirigida al inicio de la lista del vertice de origen.
 * @param origen Indice del vertice de salida.
 * @param destino Indice del vertice de llegada.
 * @param movimiento Direccion del hueco que lleva de origen a destino.
 * @return true si se agrego, false si esa arista ya existia.
 * @throw out_of_range si algun indice no existe.
 */
bool GrafoEstados::agregarArista(int origen, int destino, Tablero::Direccion movimiento)
{
    if (tieneArista(origen, destino))   // tambien valida los dos indices
    {
        return false;
    }

    Arista* nueva = new Arista;
    nueva->destino = destino;
    nueva->movimiento = movimiento;
    nueva->siguiente = vertices_[origen].aristas;   // apunta a la que era la primera
    vertices_[origen].aristas = nueva;              // y ahora la nueva es la primera
    cantidadAristas_++;

    return true;
}

/**
 * @brief Cuenta las aristas que salen de un vertice.
 * @param indice Indice del vertice.
 * @return Grado de salida del vertice.
 * @throw out_of_range si el indice no existe.
 */
int GrafoEstados::obtenerGrado(int indice) const
{
    validarIndice(indice);

    int grado = 0;
    Arista* actual = vertices_[indice].aristas;
    while (actual != nullptr)
    {
        grado++;
        actual = actual->siguiente;
    }
    return grado;
}

/**
 * @brief Marca un vertice como explorado.
 * @param indice Indice del vertice.
 * @throw out_of_range si el indice no existe.
 */
void GrafoEstados::marcarExplorado(int indice)
{
    validarIndice(indice);
    vertices_[indice].explorado = true;
}

/**
 * @brief Indica si un vertice ya fue explorado.
 * @param indice Indice del vertice.
 * @return true si ya fue explorado.
 * @throw out_of_range si el indice no existe.
 */
bool GrafoEstados::estaExplorado(int indice) const
{
    validarIndice(indice);
    return vertices_[indice].explorado;
}

/**
 * @brief Indica cuantos vertices tiene el grafo.
 * @return Cantidad de vertices.
 */
int GrafoEstados::obtenerCantidadVertices() const { return cantidadVertices_; }

/**
 * @brief Indica cuantas aristas tiene el grafo.
 * @return Cantidad de aristas.
 */
int GrafoEstados::obtenerCantidadAristas() const { return cantidadAristas_; }