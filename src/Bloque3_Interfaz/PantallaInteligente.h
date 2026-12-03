/**
 * @file PantallaInteligente.h
 * @brief Definición de la clase PantallaInteligente para visualizar la solución A* paso a paso.
 */

#ifndef PANTALLAINTELIGENTE_H
#define PANTALLAINTELIGENTE_H

#include <string>

#include "ComponentesUI.h"
#include "Pantallas.h"
#include "Solucion.h"
#include "Tablero.h"

/**
 * @brief Modo inteligente: permite configurar inicio y meta, ejecutar A* y recorrer la solución.
 *
 * Permite seleccionar y permutar casillas en los tableros de inicio y meta,
 * solicitar el cálculo del camino óptimo con A* (notificando cuando no existe
 * solución) y avanzar o retroceder paso a paso o en reproducción automática.
 */
class PantallaInteligente : public Pantalla {
public:
    /**
     * @brief Inicializa la pantalla con un tablero inicial aleatorio y la meta estándar.
     * @param aplicacion Referencia a la instancia de @c Aplicacion.
     */
    explicit PantallaInteligente(Aplicacion& aplicacion);

    void manejarEvento(const sf::Event& evento) override;
    void actualizar() override;
    void dibujar(sf::RenderWindow& ventana) override;

private:
    int inicio_[Tablero::TOTAL_CASILLAS];
    int meta_[Tablero::TOTAL_CASILLAS];   
    int tableroSeleccionado_;            
    int posicionSeleccionada_;           
    Solucion solucion_;                 
    bool haySolucion_;                   
    Tablero reproduccion_;               
    int pasoActual_;                   
    bool automatico_;                    
    sf::Clock reloj_;                   
    std::string mensaje_;                
    Boton botonAleatorio_;            
    Boton botonMetaEstandar_;         
    Boton botonResolver_;                
    Boton botonAnterior_;              
    Boton botonSiguiente_;                
    Boton botonAutomatico_;              
    Boton botonMenu_;                    

    /**
     * @brief Genera un estado inicial aleatorio resoluble respecto a @c meta_.
     */
    void ponerInicioAleatorio();

    /**
     * @brief Limpia la solución actual y reinicia selección y reproducción.
     */
    void descartarSolucion();

    /**
     * @brief Selecciona o intercambia una casilla en el tablero de inicio (@c 0) o meta (@c 1).
     * @param tablero Identificador del tablero (@c 0 = inicio, @c 1 = meta).
     * @param posicion Índice de la casilla tocada en el rango @c [0, 8].
     * @throws std::invalid_argument Si @p tablero no es @c 0 ni @c 1.
     * @throws std::out_of_range Si @p posicion está fuera del rango @c [0, 8].
     */
    void tocarFicha(int tablero, int posicion);

    /**
     * @brief Ejecuta A* entre @c inicio_ y @c meta_ y prepara la reproducción del camino.
     */
    void resolver();

    /**
     * @brief Posiciona @c reproduccion_ tras aplicar los primeros @p paso movimientos.
     * @param paso Cantidad de movimientos a aplicar en el rango @c [0, solucion_.obtenerCantidad()].
     * @throws std::out_of_range Si @p paso está fuera del rango válido.
     * @throws std::logic_error Si algún movimiento de la solución no es aplicable.
     */
    void irAPaso(int paso);
};

#endif