#include "SolucionadorAEstrella.h"
#include "Monticulo.h"
#include "GrafoEstados.h"
#include "RegistroNodos.h"
#include "PilaNodos.h"

/**
 * @brief Crea el solucionador con la heuristica que usara.
 * @param heuristica Heuristica para calcular h.
 */
SolucionadorAEstrella::SolucionadorAEstrella(const Heuristica& heuristica)
    : heuristica_(heuristica), estadosExplorados_(0)
{
}

/**
 * @brief Arma la lista de movimientos siguiendo los padres desde la meta.
 *
 * Los padres se apilan de la meta hacia el inicio; al desapilar salen del inicio
 * hacia la meta. El primero que sale es el nodo inicial, que no tiene movimiento.
 *
 * @param nodoMeta Nodo en el que se llego a la meta.
 * @param solucion Aqui se guardan los movimientos, del inicio a la meta.
 */
void SolucionadorAEstrella::reconstruirCamino(Nodo* nodoMeta, Solucion& solucion) const
{
    PilaNodos pila;
    Nodo* actual = nodoMeta;

    while (actual != nullptr)
    {
        pila.apilar(actual);
        actual = actual->obtenerPadre();
    }

    int cantidad = pila.obtenerCantidad() - 1;   // el nodo inicial no cuenta como movimiento
    Tablero::Direccion* movimientos = nullptr;
    if (cantidad > 0)
    {
        movimientos = new Tablero::Direccion[cantidad];
    }

    pila.desapilar();   // se descarta el nodo inicial
    for (int i = 0; i < cantidad; i++)
    {
        movimientos[i] = pila.desapilar()->obtenerMovimiento();
    }

    solucion.guardar(movimientos, cantidad);
    delete[] movimientos;
}

/**
 * @brief Busca el camino mas corto de inicio a meta con A*.
 * @param inicio Tablero de partida.
 * @param meta Tablero que se quiere alcanzar.
 * @param solucion Aqui se guardan los movimientos en orden.
 * @return true si hay solucion; false si el inicio no puede llegar a la meta.
 */
bool SolucionadorAEstrella::resolver(const Tablero& inicio, const Tablero& meta, Solucion& solucion)
{
    solucion.limpiar();
    estadosExplorados_ = 0;

    // Si la paridad de inversiones no coincide, no existe solucion: no se busca
    if (!inicio.puedeLlegarA(meta))
    {
        return false;
    }

    GrafoEstados grafo;           // estados descubiertos, aristas y marca de explorado
    Monticulo pendientes;         // nodos por explorar, el de menor f sale primero
    RegistroNodos registro;       // dueno de todos los nodos creados

    Tablero::Direccion direcciones[4] = {
        Tablero::Direccion::ARRIBA, Tablero::Direccion::ABAJO,
        Tablero::Direccion::IZQUIERDA, Tablero::Direccion::DERECHA };

    // El nodo inicial: g = 0, sin padre
    Nodo* nodoInicial = registro.crear(inicio, 0, heuristica_.calcular(inicio, meta),
                                       nullptr, Tablero::Direccion::ARRIBA);
    grafo.agregarEstado(inicio);
    pendientes.insertar(nodoInicial);

    while (!pendientes.estaVacio())
    {
        Nodo* actual = pendientes.extraerMinimo();   // 1. Seleccion: el de menor f
        int indiceActual = grafo.obtenerIndice(actual->obtenerTablero());

        // Un tablero puede estar varias veces en pendientes; solo se explora una vez
        if (grafo.estaExplorado(indiceActual))
        {
            continue;
        }

        // Si es la meta, termina: se reconstruye el camino con los padres
        if (actual->obtenerTablero() == meta)
        {
            reconstruirCamino(actual, solucion);
            return true;
        }

        grafo.marcarExplorado(indiceActual);
        estadosExplorados_++;

        // 2. Expansion: se prueba mover el hueco en las 4 direcciones
        for (int i = 0; i < 4; i++)
        {
            if (!actual->obtenerTablero().puedeMover(direcciones[i]))
            {
                continue;
            }

            Tablero tableroHijo = actual->obtenerTablero();   // copia del tablero
            tableroHijo.mover(direcciones[i]);                // la jugada se hace en la copia

            int indiceHijo = grafo.agregarEstado(tableroHijo);
            grafo.agregarArista(indiceActual, indiceHijo, direcciones[i]);

            if (grafo.estaExplorado(indiceHijo))
            {
                continue;   // ese tablero ya se exploro: no hay que volver a el
            }

            // 3. Generacion de sucesores: f = g + h decide su prioridad
            Nodo* hijo = registro.crear(tableroHijo, actual->obtenerG() + 1,
                                        heuristica_.calcular(tableroHijo, meta),
                                        actual, direcciones[i]);
            pendientes.insertar(hijo);
        }
    }

    return false;   // no deberia pasar si el tablero tiene solucion
}

/**
 * @brief Indica cuantos estados se expandieron en la ultima busqueda.
 * @return Cantidad de estados explorados.
 */
int SolucionadorAEstrella::obtenerEstadosExplorados() const { return estadosExplorados_; }