/**
 * @file Aplicacion.h
 * @brief Definición de la clase Aplicacion, coordinadora de la ventana y las pantallas.
 */

#ifndef APLICACION_H
#define APLICACION_H

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>

#include "ComponentesUI.h"
#include "Heuristica.h"
#include "Pantallas.h"
#include "ReglasJuego.h"
#include "SolucionadorAEstrella.h"

/**
 * @brief Controla el ciclo principal de la interfaz gráfica y los recursos compartidos.
 *
 * Administra la ventana SFML, la fuente tipográfica, el gestor de sonido, el
 * gestor de puntuaciones, la heurística y el solucionador A*, el alias del jugador
 * y la pantalla activa mediante punteros únicos (@c std::unique_ptr).
 */
class Aplicacion {
public:
    static constexpr unsigned ANCHO = 960;
    static constexpr unsigned ALTO = 640; 

    /**
     * @brief Inicializa la ventana, carga una fuente disponible y crea el menú inicial.
     * @throws std::runtime_error Si no es posible abrir ninguna de las fuentes previstas.
     */
    Aplicacion();

    Aplicacion(const Aplicacion&) = delete;
    Aplicacion& operator=(const Aplicacion&) = delete;

    /**
     * @brief Ejecuta el bucle principal de eventos, actualización y renderizado.
     */
    void ejecutar();

    /**
     * @brief Programa un cambio de pantalla para aplicarse al cierre del ciclo actual.
     * @param nueva Puntero único a la nueva pantalla (debe ser no nulo).
     * @throws std::invalid_argument Si @p nueva es @c nullptr.
     */
    void cambiarPantalla(std::unique_ptr<Pantalla> nueva);

    /**
     * @brief Cierra la ventana principal y finaliza el ciclo de ejecución.
     */
    void cerrar();

    /**
     * @brief Devuelve la fuente tipográfica cargada para los textos de la interfaz.
     * @return Referencia constante a @c sf::Font.
     */
    const sf::Font& obtenerFuente() const;

    /**
     * @brief Devuelve el gestor de efectos de sonido.
     * @return Referencia a @c GestorSonido.
     */
    GestorSonido& obtenerSonido();

    /**
     * @brief Devuelve el gestor de puntuaciones de la partida/sesión.
     * @return Referencia a @c GestorPuntuaciones.
     */
    GestorPuntuaciones& obtenerPuntuaciones();

    /**
     * @brief Devuelve el solucionador de búsqueda configurado (A* con Manhattan).
     * @return Referencia a la interfaz @c Solucionador.
     */
    Solucionador& obtenerSolucionador();

    /**
     * @brief Devuelve el alias actual del jugador.
     * @return Referencia constante a la cadena del alias.
     */
    const std::string& obtenerAlias() const;

    /**
     * @brief Actualiza el alias del jugador actual.
     * @param alias Nuevo nombre o alias a registrar.
     */
    void establecerAlias(const std::string& alias);

private:
    sf::RenderWindow ventana_;               
    sf::Font fuente_;                  
    GestorSonido sonido_;                  
    GestorPuntuaciones puntuaciones_;         
    HeuristicaManhattan heuristica_;         
    SolucionadorAEstrella solucionador_;   
    std::string alias_;                      
    std::unique_ptr<Pantalla> pantallaActual_; 
    std::unique_ptr<Pantalla> pantallaPendiente_; 
};

#endif