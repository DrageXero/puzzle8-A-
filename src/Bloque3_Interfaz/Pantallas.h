/**
 * @file Pantallas.h
 * @brief Definición de la clase base Pantalla y de las pantallas de menú y puntuaciones.
 */

#ifndef PANTALLAS_H
#define PANTALLAS_H

#include <SFML/Graphics.hpp>
#include <string>

#include "ComponentesUI.h"

class Aplicacion;

/**
 * @brief Interfaz base polimórfica para todas las pantallas de la aplicación.
 *
 * Permite a @c Aplicacion delegar eventos, actualización y dibujo sin depender
 * de los detalles concretos de cada pantalla.
 */
class Pantalla {
public:
    /**
     * @brief Inicializa la pantalla con acceso a la aplicación principal.
     * @param aplicacion Referencia a la instancia de @c Aplicacion.
     */
    explicit Pantalla(Aplicacion& aplicacion) : aplicacion_(aplicacion) {}

    /**
     * @brief Destructor virtual por defecto para destruir pantallas desde la base.
     */
    virtual ~Pantalla() = default;

    Pantalla(const Pantalla&) = delete;
    Pantalla& operator=(const Pantalla&) = delete;

    /**
     * @brief Procesa un evento de ventana (ratón, teclado o entrada de texto).
     * @param evento Evento SFML recibido en el ciclo actual.
     */
    virtual void manejarEvento(const sf::Event& evento) = 0;

    /**
     * @brief Actualiza la lógica o animaciones de la pantalla en cada fotograma.
     */
    virtual void actualizar() {}

    /**
     * @brief Dibuja el contenido visual de la pantalla en @p ventana.
     * @param ventana Ventana gráfica de destino.
     */
    virtual void dibujar(sf::RenderWindow& ventana) = 0;

protected:
    Aplicacion& aplicacion_; ///< Referencia a @c Aplicacion para recursos, audio y navegación.
};

/**
 * @brief Pantalla principal del juego para ingresar el alias y elegir modo o puntuaciones.
 */
class PantallaMenu : public Pantalla {
public:
    /**
     * @brief Construye el menú principal y configura sus botones.
     * @param aplicacion Referencia a la instancia de @c Aplicacion.
     */
    explicit PantallaMenu(Aplicacion& aplicacion);

    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;

private:
    std::string alias_;      
    std::string mensaje_;   
    Boton botonNivel1_;     
    Boton botonNivel2_;      
    Boton botonInteligente_; 
    Boton botonPuntuaciones_; 
    Boton botonSalir_;       

    /**
     * @brief Verifica que el alias no esté vacío y lo guarda en @c Aplicacion.
     * @return @c true si el alias es válido, @c false si falta ingresarlo.
     */
    bool validarAlias();
};

/**
 * @brief Pantalla que muestra el ranking de puntuaciones de mayor a menor.
 */
class PantallaPuntuaciones : public Pantalla {
public:
    /**
     * @brief Construye la pantalla y ordena las puntuaciones registradas.
     * @param aplicacion Referencia a la instancia de @c Aplicacion.
     */
    explicit PantallaPuntuaciones(Aplicacion& aplicacion);

    void manejarEvento(const sf::Event& evento) override;
    void dibujar(sf::RenderWindow& ventana) override;

private:
    Boton botonVolver_;
};

#endif