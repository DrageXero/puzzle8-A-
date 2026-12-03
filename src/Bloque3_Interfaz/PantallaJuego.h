/**
 * @file PantallaJuego.h
 * @brief Definición de la clase PantallaJuego para el modo de juego manual.
 */

#ifndef PANTALLAJUEGO_H
#define PANTALLAJUEGO_H

#include <memory>
#include <string>

#include "ComponentesUI.h"
#include "Pantallas.h"
#include "ReglasJuego.h"
#include "Tablero.h"

/**
 * @brief Pantalla del modo manual en la que el jugador resuelve el 8-puzzle con el ratón.
 *
 * Permite iniciar partidas aleatorias con solución garantizada, solicitar pistas
 * calculadas mediante el solucionador configurado y aplicar las reglas, límites y
 * puntuación definidos por el @c Nivel seleccionado.
 */
class PantallaJuego : public Pantalla {
public:
    /**
     * @brief Crea la pantalla de juego manual e inicia una nueva partida.
     * @param aplicacion Referencia a la instancia de @c Aplicacion.
     * @param nivel Reglas del nivel de dificultad (propiedad transferida a la pantalla).
     * @throws std::invalid_argument Si @p nivel es @c nullptr.
     */
    PantallaJuego(Aplicacion& aplicacion, std::unique_ptr<Nivel> nivel);

    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;

private:
    std::unique_ptr<Nivel> nivel_;
    Tablero actual_;           
    Tablero meta_;               
    int movimientos_;             
    int pistas_;                 
    int limiteMovimientos_;      
    int posicionPista_;          
    bool terminado_;          
    std::string mensaje_;       
    Boton botonPista_;          
    Boton botonNuevo_;           
    Boton botonMenu_;        

    /**
     * @brief Genera un nuevo tablero inicial con solución y reinicia contadores de partida.
     */
    void iniciarJuegoNuevo();

    /**
     * @brief Solicita el siguiente movimiento al solucionador y resalta la ficha sugerida.
     */
    void pedirPista();

    /**
     * @brief Intenta mover la ficha en @p posicion y evalúa victoria, derrota o continuación.
     * @param posicion Índice de la casilla (@c 0..8) tocada por el jugador.
     */
    void intentarMoverFicha(int posicion);
};

#endif