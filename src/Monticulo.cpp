#include "Monticulo.h"
#include <stdexcept>

/**
 * @brief Crea un monticulo vacio con memoria para capacidadInicial nodos.
 * @param capacidadInicial Cantidad de nodos que caben al inicio (mayor que 0).
 * @throw invalid_argument si la capacidad no es mayor que 0.
 */
Monticulo::Monticulo(int capacidadInicial)
{
    if (capacidadInicial <= 0)
    {
        throw invalid_argument("La capacidad del monticulo debe ser mayor que 0");
    }

    capacidad_ = capacidadInicial;
    cantidad_ = 0;
    datos_ = new Nodo*[capacidad_];

}

Monticulo::~Monticulo()
{
    delete[] datos_;
}

/**
 * @brief Decide cual de dos nodos debe salir primero.
 * @param a Primer nodo.
 * @param b Segundo nodo.
 * @return true si a tiene menor f; si empatan en f, true si a tiene menor h.
 */
bool Monticulo::tienePrioridad(const Nodo* a, const Nodo* b)
{
    if(a -> obtenerF() != b -> obtenerF())
    {
        return a -> obtenerF() < b -> obtenerF();
    }
 return a->obtenerH() < b->obtenerH();  
}

/**
 * @brief Intercambia los nodos de dos posiciones del arreglo.
 * @param i Primera posicion.
 * @param j Segunda posicion.
 */
void Monticulo::intercambiar(int i, int j)
{
    Nodo* auxiliar = datos_[i];
    datos_[i] = datos_[j];
    datos_[j] = auxiliar;
}

/**
 * @brief Sube el nodo de una posicion mientras sea mejor que su padre.
 * @param indice Posicion del nodo que se acomoda.
 */
void Monticulo::subir(int indice)
{
    while (indice > 0)
    {
        int padre = (indice - 1) / 2;   

        if (tienePrioridad(datos_[indice], datos_[padre]))
        {
            intercambiar(indice, padre);  
            indice = padre;
        }
        else
        {
            break;  
        }
    }
}

/**
 * @brief Baja el nodo de una posicion mientras algun hijo sea mejor que el.
 * @param indice Posicion del nodo que se acomoda.
 */
void Monticulo::bajar(int indice)
{
    while (true)
    {
        int izquierdo = 2 * indice + 1;
        int derecho = 2 * indice + 2;
        int menor = indice;  

        if (izquierdo < cantidad_ && tienePrioridad(datos_[izquierdo], datos_[menor]))
        {
            menor = izquierdo;
        }
        if (derecho < cantidad_ && tienePrioridad(datos_[derecho], datos_[menor]))
        {
            menor = derecho;
        }

        if (menor == indice)
        {
            break;  
        }

        intercambiar(indice, menor); 
        indice = menor;
    }
}

/// Crea un arreglo del doble de tamano, copia los nodos y libera el viejo.
void Monticulo::duplicarCapacidad()
{
    int nuevaCapacidad = capacidad_ * 2;
    Nodo** nuevosDatos = new Nodo*[nuevaCapacidad];

    for (int i = 0; i < cantidad_; i++)
    {
        nuevosDatos[i] = datos_[i];
    }

    delete[] datos_;
    datos_ = nuevosDatos;
    capacidad_ = nuevaCapacidad;
}

/**
 * @brief Inserta un nodo al final y lo hace subir hasta su lugar.
 * @param nodo Nodo a insertar.
 * @throw invalid_argument si el puntero es nulo.
 */
void Monticulo::insertar(Nodo* nodo)
{
    if (nodo == nullptr)
    {
        throw invalid_argument("No se puede insertar un nodo nulo");
    }

    if (cantidad_ == capacidad_)
    {
        duplicarCapacidad();  
    }

    datos_[cantidad_] = nodo;
    cantidad_++;
    subir(cantidad_ - 1);
}

/**
 * @brief Devuelve el nodo con menor f sin sacarlo.
 * @return Puntero al nodo de la raiz.
 * @throw underflow_error si el monticulo esta vacio.
 */
Nodo* Monticulo::obtenerMinimo() const
{
    if (cantidad_ == 0)
    {
        throw underflow_error("El monticulo esta vacio");
    }
    return datos_[0];
}

/**
 * @brief Saca el nodo con menor f: el ultimo ocupa la raiz y baja hasta su lugar.
 * @return Puntero al nodo con menor f.
 * @throw underflow_error si el monticulo esta vacio.
 */
Nodo* Monticulo::extraerMinimo()
{
    if (cantidad_ == 0)
    {
        throw underflow_error("El monticulo esta vacio");
    }

    Nodo* minimo = datos_[0];  

    cantidad_--;
    datos_[0] = datos_[cantidad_];  
    bajar(0);

    return minimo;
}

/**
 * @brief Indica si el monticulo no tiene nodos.
 * @return true si cantidad_ es 0.
 */
bool Monticulo::estaVacio() const { return cantidad_ == 0; }

/**
 * @brief Indica cuantos nodos hay guardados.
 * @return Cantidad de nodos.
 */
int Monticulo::obtenerCantidad() const { return cantidad_; }