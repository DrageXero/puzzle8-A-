#include "Tablero.h"
#include "Heuristica.h"
#include "Nodo.h"
#include "Monticulo.h"
#include "TablaHash.h"
#include "GrafoEstados.h"
#include "PilaNodos.h"
#include "SolucionadorAEstrella.h"
#include <iostream>
#include <stdexcept>

void verificar(const string& nombre, bool condicion)
{
    cout << (condicion ? "[PASA]  " : "[FALLA] ") << nombre << endl;
}

bool solucionLlegaALaMeta(const Tablero& inicio, const Tablero& meta, const Solucion& solucion)
{
    Tablero actual = inicio;
    for (int i = 0; i < solucion.obtenerCantidad(); i++)
    {
        if (!actual.mover(solucion.obtenerMovimiento(i)))
        {
            return false;
        }
    }
    return actual == meta;
}

int main()
{
    //---Pruebas Tablero---
    Tablero t; 
    verificar("Tablero inicial correcto", t.aTexto() == "1 2 3\n4 5 6\n7 8 _\n");
    verificar("No se puede mover abajo desde la esquina", !t.mover(Tablero::Direccion::ABAJO));
    verificar("Mover contra la pared no cambia el tablero", t == Tablero());
    verificar("Mover ARRIBA funciona", t.mover(Tablero::Direccion::ARRIBA) && t.obtenerPosicionVacio() == 5);

    Tablero clic;
    verificar("Clic en ficha lejana devuelve false", !clic.moverFichaEnPosicionMouse(0));
    verificar("Clic en posicion 20 devuelve false", !clic.moverFichaEnPosicionMouse(20));
    verificar("Clic en ficha pegada al hueco funciona", clic.moverFichaEnPosicionMouse(5));

    // 6. Valores invalidos lanzan excepcion
    bool lanzo = false;
    try
    {
        int malo[9] = {1, 1, 3, 4, 5, 6, 7, 8, 0};
        Tablero tableroMalo(malo);
    }
    catch (const invalid_argument&)
    {
        lanzo = true;
    }
    verificar("Valores repetidos", lanzo);

    // 7. Posicion fuera de rango lanza excepcion
    lanzo = false;
    try
    {
        t.obtenerValor(9);
    }   
    catch (const out_of_range&)
    {
        lanzo = true;
    }
    verificar("obtenerValor(9)", lanzo);




    //---Pruebas Heuristica de Manhattan---
    HeuristicaManhattan manhattan;
    Tablero meta;   // 1 2 3 / 4 5 6 / 7 8 _
    verificar("Manhattan: la meta contra si misma da 0", manhattan.calcular(meta, meta) == 0);

    int pdf[9] = {1, 3, 6, 4, 2, 5, 7, 8, 0};
    Tablero ejemploPDF(pdf);
    verificar("Manhattan: ejemplo del PDF da 4", manhattan.calcular(ejemploPDF, meta) == 4);

    cout << ejemploPDF.aTexto();
    cout << "h = " << manhattan.calcular(ejemploPDF, meta) << endl;



    //---Pruebas Nodo---
    Tablero inicio;
    Nodo raiz(inicio, 0, 4, nullptr, Tablero::Direccion::ARRIBA);
    Nodo hijo(inicio, 1, 3, &raiz, Tablero::Direccion::ARRIBA);

    verificar("Nodo: la raiz no tiene padre", raiz.esRaiz());
    verificar("Nodo: el hijo no es raiz", !hijo.esRaiz());
    verificar("Nodo: f = g + h", hijo.obtenerF() == 4);
    verificar("Nodo: el padre del hijo es la raiz", hijo.obtenerPadre() == &raiz);

    


    //---Pruebas Monticulo: nodos con f = 5, 3, 8, 1, 6 y 2 (g = 0, h = f)---
    Nodo n5(inicio, 0, 5, nullptr, Tablero::Direccion::ARRIBA);
    Nodo n3(inicio, 0, 3, nullptr, Tablero::Direccion::ARRIBA);
    Nodo n8(inicio, 0, 8, nullptr, Tablero::Direccion::ARRIBA);
    Nodo n1(inicio, 0, 1, nullptr, Tablero::Direccion::ARRIBA);
    Nodo n6(inicio, 0, 6, nullptr, Tablero::Direccion::ARRIBA);
    Nodo n2(inicio, 0, 2, nullptr, Tablero::Direccion::ARRIBA);

    Monticulo monticulo(2);   // capacidad chica para probar que crece
    verificar("Monticulo: empieza vacio", monticulo.estaVacio());

    monticulo.insertar(&n5);
    monticulo.insertar(&n3);
    monticulo.insertar(&n8);   // aqui se llena y se duplica la capacidad
    monticulo.insertar(&n1);
    monticulo.insertar(&n6);
    monticulo.insertar(&n2);

    verificar("Monticulo: tiene 6 nodos", !monticulo.estaVacio() && monticulo.obtenerCantidad() == 6);
    verificar("Monticulo: el minimo es el de f = 1", monticulo.obtenerMinimo() == &n1);

    verificar("Monticulo: sale primero f = 1", monticulo.extraerMinimo() == &n1);
    verificar("Monticulo: sale despues f = 2", monticulo.extraerMinimo() == &n2);
    verificar("Monticulo: sale despues f = 3", monticulo.extraerMinimo() == &n3);
    verificar("Monticulo: sale despues f = 5", monticulo.extraerMinimo() == &n5);
    verificar("Monticulo: sale despues f = 6", monticulo.extraerMinimo() == &n6);
    verificar("Monticulo: sale al final f = 8", monticulo.extraerMinimo() == &n8);
    verificar("Monticulo: queda vacio", monticulo.estaVacio());

    lanzo = false;
    try
    {
        monticulo.extraerMinimo();
    }
    catch (const underflow_error&)
    {
        lanzo = true;
    }
    verificar("Monticulo: extraer de uno vacio lanza excepcion", lanzo);

    lanzo = false;
    try
    {
        monticulo.insertar(nullptr);
    }
    catch (const invalid_argument&)
    {
        lanzo = true;
    }
    verificar("Monticulo: insertar nodo nulo lanza excepcion", lanzo);

    lanzo = false;
    try
    {
        Monticulo montMalo(0);
    }
    catch (const invalid_argument&)
    {
        lanzo = true;
    }
    verificar("Monticulo: capacidad 0 lanza excepcion", lanzo);


    //---Empate en f: sale primero el de menor h (el mas cercano a la meta)---
    Nodo empateH6(inicio, 2, 6, nullptr, Tablero::Direccion::ARRIBA);   // f = 8, h = 6
    Nodo empateH3(inicio, 5, 3, nullptr, Tablero::Direccion::ARRIBA);   // f = 8, h = 3
    monticulo.insertar(&empateH6);
    monticulo.insertar(&empateH3);
    verificar("Monticulo: con f igual sale primero el de menor h", monticulo.extraerMinimo() == &empateH3);



    //---Pruebas de la clave del Tablero---
    verificar("Clave: el tablero resuelto es 123456780", meta.obtenerClave() == 123456780);
    verificar("Clave: el ejemplo del PDF es 136425780", ejemploPDF.obtenerClave() == 136425780);

    Tablero movido;
    movido.mover(Tablero::Direccion::ARRIBA);
    verificar("Clave: tableros distintos tienen claves distintas", movido.obtenerClave() != meta.obtenerClave());

    int cero[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    Tablero conCero(cero);
    verificar("Clave: con el hueco al inicio es 12345678", conCero.obtenerClave() == 12345678);




    //---Pruebas TablaHash (tabla de 7 posiciones para forzar colisiones)---
    TablaHash tabla(7);
    verificar("TablaHash: empieza sin claves", tabla.obtenerCantidad() == 0);
    verificar("TablaHash: inserta 15", tabla.insertar(15));
    verificar("TablaHash: inserta 22 (colisiona con 15)", tabla.insertar(22));
    verificar("TablaHash: inserta 29 (colisiona con 15 y 22)", tabla.insertar(29));
    verificar("TablaHash: inserta 9", tabla.insertar(9));
    verificar("TablaHash: tiene 4 claves", tabla.obtenerCantidad() == 4);
    verificar("TablaHash: encuentra 22", tabla.contiene(22));
    verificar("TablaHash: encuentra 15 (esta al fondo de la lista)", tabla.contiene(15));
    verificar("TablaHash: no encuentra 8 (misma posicion, pero no esta)", !tabla.contiene(8));
    verificar("TablaHash: no encuentra 100", !tabla.contiene(100));
    verificar("TablaHash: insertar una clave repetida devuelve false", !tabla.insertar(15));
    verificar("TablaHash: la repetida no aumenta la cantidad", tabla.obtenerCantidad() == 4);

    lanzo = false;
    try
    {
        TablaHash mala(0);
    }
    catch (const invalid_argument&)
    {
        lanzo = true;
    }
    verificar("TablaHash: tamano 0 lanza excepcion", lanzo);

    TablaHash chica(11);   // 1000 claves en 11 posiciones: listas largas
    bool todasNuevas = true;
    for (long k = 1; k <= 1000; k++)
    {
        if (!chica.insertar(k))
        {
            todasNuevas = false;
        }
    }
    bool todasEncontradas = true;
    for (long k = 1; k <= 1000; k++)
    {
        if (!chica.contiene(k))
        {
            todasEncontradas = false;
        }
    }
    verificar("TablaHash: 1000 claves en 11 posiciones se insertan", todasNuevas && chica.obtenerCantidad() == 1000);
    verificar("TablaHash: las 1000 claves se encuentran", todasEncontradas);
    verificar("TablaHash: una clave que no se inserto no aparece", !chica.contiene(1001));

    // Uso real: recordar tableros visitados
    TablaHash visitados;
    verificar("TablaHash: marca un tablero como visitado", visitados.insertar(meta.obtenerClave()));
    verificar("TablaHash: reconoce el tablero ya visitado", visitados.contiene(meta.obtenerClave()));
    verificar("TablaHash: otro tablero no esta visitado", !visitados.contiene(movido.obtenerClave()));




    // Pruebas TablaHash como diccionario (clave -> valor)
    TablaHash dic(7);
    verificar("TablaHash: inserta clave 15 con valor 3", dic.insertar(15, 3));
    verificar("TablaHash: buscar(15) devuelve 3", dic.buscar(15) == 3);
    verificar("TablaHash: buscar de una clave ausente devuelve -1", dic.buscar(99) == -1);
    verificar("TablaHash: insertar(22) sin valor guarda 0", dic.insertar(22) && dic.buscar(22) == 0);
    


    //---Pruebas GrafoEstados---
    GrafoEstados grafo(2);   // capacidad chica para probar que crece
    verificar("Grafo: empieza sin vertices ni aristas", grafo.obtenerCantidadVertices() == 0 && grafo.obtenerCantidadAristas() == 0);
    verificar("Grafo: el primer estado es el vertice 0", grafo.agregarEstado(meta) == 0);
    verificar("Grafo: el segundo estado es el vertice 1", grafo.agregarEstado(movido) == 1);
    verificar("Grafo: agregar un estado repetido devuelve su indice", grafo.agregarEstado(meta) == 0);
    verificar("Grafo: el repetido no crea otro vertice", grafo.obtenerCantidadVertices() == 2);
    verificar("Grafo: existeEstado encuentra un estado agregado", grafo.existeEstado(movido));

    Tablero otro = movido;
    otro.mover(Tablero::Direccion::IZQUIERDA);
    verificar("Grafo: existeEstado no encuentra uno no agregado", !grafo.existeEstado(otro));
    verificar("Grafo: obtenerIndice del segundo es 1", grafo.obtenerIndice(movido) == 1);
    verificar("Grafo: obtenerIndice de uno ausente es -1", grafo.obtenerIndice(otro) == -1);
    verificar("Grafo: obtenerTablero(1) devuelve el tablero movido", grafo.obtenerTablero(1) == movido);

    verificar("Grafo: agrega la arista 0 -> 1", grafo.agregarArista(0, 1, Tablero::Direccion::ARRIBA));
    verificar("Grafo: ahora hay 1 arista", grafo.obtenerCantidadAristas() == 1);
    verificar("Grafo: la misma arista repetida devuelve false", !grafo.agregarArista(0, 1, Tablero::Direccion::ARRIBA));
    verificar("Grafo: la repetida no aumenta las aristas", grafo.obtenerCantidadAristas() == 1);
    verificar("Grafo: tieneArista(0, 1) es true", grafo.tieneArista(0, 1));
    verificar("Grafo: tieneArista(1, 0) es false (es dirigido)", !grafo.tieneArista(1, 0));
    verificar("Grafo: el grado del vertice 0 es 1", grafo.obtenerGrado(0) == 1);
    verificar("Grafo: el grado del vertice 1 es 0", grafo.obtenerGrado(1) == 0);

    lanzo = false;
    try
    {
        grafo.agregarArista(0, 5, Tablero::Direccion::ARRIBA);
    }
    catch (const out_of_range&)
    {
        lanzo = true;
    }
    verificar("Grafo: arista a un vertice que no existe lanza excepcion", lanzo);

    lanzo = false;
    try
    {
        grafo.obtenerTablero(-1);
    }
    catch (const out_of_range&)
    {
        lanzo = true;
    }
    verificar("Grafo: obtenerTablero(-1) lanza excepcion", lanzo);

    verificar("Grafo: un vertice nuevo no esta explorado", !grafo.estaExplorado(0));
    grafo.marcarExplorado(0);
    verificar("Grafo: despues de marcarlo esta explorado", grafo.estaExplorado(0));
    verificar("Grafo: otro vertice sigue sin explorar", !grafo.estaExplorado(1));

    // Crecimiento: con capacidad 2 se agregan mas estados
    int indiceOtro = grafo.agregarEstado(otro);
    Tablero cuarto = otro;
    cuarto.mover(Tablero::Direccion::ABAJO);
    int indiceCuarto = grafo.agregarEstado(cuarto);
    verificar("Grafo: crece al llenarse y tiene 4 vertices", grafo.obtenerCantidadVertices() == 4 && indiceOtro == 2 && indiceCuarto == 3);
    verificar("Grafo: despues de crecer conserva las aristas", grafo.tieneArista(0, 1) && grafo.obtenerGrado(0) == 1);
    verificar("Grafo: despues de crecer conserva los tableros", grafo.obtenerTablero(3) == cuarto && grafo.obtenerTablero(0) == meta);
    verificar("Grafo: despues de crecer conserva lo explorado", grafo.estaExplorado(0));

    lanzo = false;
    try
    {
        GrafoEstados malo(0);
    }
    catch (const invalid_argument&)
    {
        lanzo = true;
    }
    verificar("Grafo: capacidad 0 lanza excepcion", lanzo);



    //---Pruebas PilaNodos---
    PilaNodos pila;
    verificar("Pila: empieza vacia", pila.estaVacia());

    pila.apilar(&n5);
    pila.apilar(&n3);
    pila.apilar(&n8);
    verificar("Pila: tiene 3 nodos apilados", !pila.estaVacia() && pila.obtenerCantidad() == 3);
    verificar("Pila: el tope es el ultimo apilado", pila.obtenerTope() == &n8);
    verificar("Pila: obtenerTope no saca nada", pila.obtenerCantidad() == 3);

    verificar("Pila: sale primero el ultimo apilado", pila.desapilar() == &n8);
    verificar("Pila: sale despues el segundo", pila.desapilar() == &n3);
    verificar("Pila: sale al final el primero apilado", pila.desapilar() == &n5);
    verificar("Pila: queda vacia", pila.estaVacia() && pila.obtenerCantidad() == 0);

    lanzo = false;
    try
    {
        pila.desapilar();
    }
    catch (const underflow_error&)
    {
        lanzo = true;
    }
    verificar("Pila: desapilar de una vacia lanza excepcion", lanzo);

    lanzo = false;
    try
    {
        pila.obtenerTope();
    }
    catch (const underflow_error&)
    {
        lanzo = true;
    }
    verificar("Pila: obtenerTope de una vacia lanza excepcion", lanzo);

    lanzo = false;
    try
    {
        pila.apilar(nullptr);
    }
    catch (const invalid_argument&)
    {
        lanzo = true;
    }
    verificar("Pila: apilar un nodo nulo lanza excepcion", lanzo);

    // Uso real: invertir el camino siguiendo los padres (hijo -> raiz)
    PilaNodos camino;
    Nodo* actual = &hijo;
    while (actual != nullptr)
    {
        camino.apilar(actual);
        actual = actual->obtenerPadre();
    }
    verificar("Pila: al invertir el camino sale primero la raiz", camino.desapilar() == &raiz);
    verificar("Pila: y despues el hijo", camino.desapilar() == &hijo);

    PilaNodos llena;   // se destruye con nodos adentro: no debe haber fugas
    llena.apilar(&n5);
    llena.apilar(&n3);



    //---Pruebas de solubilidad---
    verificar("Solucion: el tablero resuelto tiene 0 inversiones", meta.contarInversiones() == 0);
    verificar("Solucion: el ejemplo del PDF tiene 5 inversiones", ejemploPDF.contarInversiones() == 5);
    verificar("Solucion: el hueco no cuenta (el tablero movido tiene 2 inversiones)", movido.contarInversiones() == 2);
    verificar("Solucion: la meta puede llegar a si misma", meta.puedeLlegarA(meta));
    verificar("Solucion: un tablero con un movimiento si llega a la meta", movido.puedeLlegarA(meta));
    verificar("Solucion: el ejemplo del PDF NO llega a la meta", !ejemploPDF.puedeLlegarA(meta));
    verificar("Solucion: es simetrica (la meta tampoco llega al ejemplo)", !meta.puedeLlegarA(ejemploPDF));

    int dosFichas[9] = {2, 1, 3, 4, 5, 6, 7, 8, 0};
    Tablero intercambiado(dosFichas);
    verificar("Solucion: dos fichas intercambiadas no llegan a la meta", !intercambiado.puedeLlegarA(meta));
    verificar("Solucion: con otra meta elegida si pueden llegar entre si", ejemploPDF.puedeLlegarA(intercambiado));







    //---Pruebas del ciclo de A*---
    SolucionadorAEstrella solucionador(manhattan);
    Solucion solucion;

    verificar("A*: de la meta a la meta no necesita movimientos", solucionador.resolver(meta, meta, solucion) && solucion.obtenerCantidad() == 0);

    int unMov[9] = {1, 2, 3, 4, 5, 6, 7, 0, 8};
    Tablero cercano(unMov);
    verificar("A*: un tablero a un movimiento se resuelve en 1", solucionador.resolver(cercano, meta, solucion) && solucion.obtenerCantidad() == 1);
    verificar("A*: ese movimiento es DERECHA", solucion.obtenerMovimiento(0) == Tablero::Direccion::DERECHA);

    int dosMov[9] = {1, 2, 3, 4, 5, 6, 0, 7, 8};
    Tablero dosMovimientos(dosMov);
    verificar("A*: un tablero a dos movimientos se resuelve en 2", solucionador.resolver(dosMovimientos, meta, solucion) && solucion.obtenerCantidad() == 2);
    verificar("A*: aplicar esos 2 movimientos llega a la meta", solucionLlegaALaMeta(dosMovimientos, meta, solucion));

    verificar("A*: el ejemplo del PDF no tiene solucion", !solucionador.resolver(ejemploPDF, meta, solucion));
    verificar("A*: sin solucion la lista de movimientos queda vacia", solucion.obtenerCantidad() == 0);

    int medio[9] = {3, 1, 2, 4, 5, 6, 7, 8, 0};
    Tablero intermedio(medio);
    verificar("A*: un tablero mediano se resuelve con el minimo de movimientos (16)", solucionador.resolver(intermedio, meta, solucion) && solucion.obtenerCantidad() == 16);
    verificar("A*: aplicar esos 16 movimientos llega a la meta", solucionLlegaALaMeta(intermedio, meta, solucion));

    int dificil[9] = {8, 6, 7, 2, 5, 4, 3, 0, 1};
    Tablero tableroDificil(dificil);
    verificar("A*: el tablero mas dificil se resuelve en 31 movimientos", solucionador.resolver(tableroDificil, meta, solucion) && solucion.obtenerCantidad() == 31);
    verificar("A*: aplicar esos 31 movimientos llega a la meta", solucionLlegaALaMeta(tableroDificil, meta, solucion));
    verificar("A*: se exploraron estados para encontrarlo", solucionador.obtenerEstadosExplorados() > 0);

    verificar("A*: con otra meta elegida tambien resuelve (12 movimientos)", solucionador.resolver(ejemploPDF, intercambiado, solucion) && solucion.obtenerCantidad() == 12);
    verificar("A*: aplicar esos 12 movimientos llega a la meta elegida", solucionLlegaALaMeta(ejemploPDF, intercambiado, solucion));

    verificar("A*: reusar la misma Solucion reemplaza la anterior", solucionador.resolver(meta, meta, solucion) && solucion.obtenerCantidad() == 0);

    Solucionador* general = &solucionador;
    verificar("A*: tambien funciona usado como Solucionador (polimorfismo)", general->resolver(cercano, meta, solucion) && solucion.obtenerCantidad() == 1);

    lanzo = false;
    try
    {
        solucion.obtenerMovimiento(5);
    }
    catch (const out_of_range&)
    {
        lanzo = true;
    }
    verificar("Solucion: pedir un movimiento que no existe lanza excepcion", lanzo);

    return 0;
}