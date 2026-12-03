/**
 * @file ComponentesUI.h
 * @brief Componentes reutilizables de interfaz gráfica y audio para el 8-puzzle.
 */

#ifndef COMPONENTESUI_H
#define COMPONENTESUI_H

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>

#include "Tablero.h"

/**
 * @brief Botón rectangular interactivo con texto centrado y detección de clic.
 */
class Boton {
public:
    /**
     * @brief Construye un botón en la posición y dimensiones indicadas.
     * @param texto Etiqueta visible del botón.
     * @param x Coordenada horizontal de la esquina superior izquierda.
     * @param y Coordenada vertical de la esquina superior izquierda.
     * @param ancho Ancho del botón (debe ser mayor que @c 0).
     * @param alto Alto del botón (debe ser mayor que @c 0).
     * @throws std::invalid_argument Si @p ancho o @p alto son menores o iguales a @c 0.
     */
    Boton(const std::string& texto, float x, float y, float ancho, float alto);

    /**
     * @brief Actualiza el texto mostrado en el botón.
     * @param texto Nuevo texto del botón.
     */
    void establecerTexto(const std::string& texto);

    /**
     * @brief Habilita o deshabilita la interacción del botón.
     * @param activo @c true para permitir clics, @c false para desactivarlo.
     */
    void establecerActivo(bool activo);

    /**
     * @brief Indica si @p punto cae dentro del área del botón y este está activo.
     * @param punto Coordenadas del cursor en la ventana.
     * @return @c true si el botón está activo y contiene @p punto.
     */
    bool fueTocado(sf::Vector2f punto) const;

    /**
     * @brief Dibuja el botón aplicando estilo de hover o desactivado según corresponda.
     * @param ventana Ventana de destino donde se dibuja.
     * @param fuente Fuente tipográfica para el texto.
     * @param raton Posición actual del cursor en la ventana.
     */
    void dibujar(sf::RenderWindow& ventana, const sf::Font& fuente, sf::Vector2f raton) const;

private:
    std::string texto_; 
    sf::FloatRect area_; 
    bool activo_;      
};

/**
 * @brief Funciones utilitarias para renderizar texto en la ventana.
 */
namespace Texto {
    /**
     * @brief Dibuja una cadena de texto en las coordenadas indicadas.
     * @param ventana Ventana de destino.
     * @param fuente Fuente tipográfica utilizada.
     * @param contenido Texto a renderizar.
     * @param x Coordenada horizontal inicial.
     * @param y Coordenada vertical inicial.
     * @param tamano Tamaño de fuente en píxeles.
     * @param color Color del texto (por defecto blanco).
     */
    void dibujar(sf::RenderWindow& ventana, const sf::Font& fuente, const std::string& contenido,
                 float x, float y, unsigned tamano, sf::Color color = sf::Color::White);
}

/**
 * @brief Renderiza un tablero 3x3 y mapea coordenadas de ratón a casillas (@c 0..8).
 */
class VistaTablero {
public:
    /**
     * @brief Dibuja el tablero a partir de un arreglo de @c TOTAL_CASILLAS enteros.
     * @param ventana Ventana de destino.
     * @param fuente Fuente tipográfica para los números de las fichas.
     * @param valores Arreglo de 9 valores (@c 0 representa el espacio vacío).
     * @param origen Esquina superior izquierda del tablero en píxeles.
     * @param tamanoCasilla Lado de cada casilla en píxeles (debe ser mayor que @c 0).
     * @param resaltada Índice (@c 0..8) con borde amarillo de pista, o @c -1.
     * @param seleccionada Índice (@c 0..8) con borde naranja de selección, o @c -1.
     * @throws std::invalid_argument Si @p tamanoCasilla es menor o igual a @c 0.
     */
    static void dibujar(sf::RenderWindow& ventana, const sf::Font& fuente,
                        const int (&valores)[Tablero::TOTAL_CASILLAS],
                        sf::Vector2f origen, float tamanoCasilla,
                        int resaltada = -1, int seleccionada = -1);

    /**
     * @brief Dibuja el tablero a partir de una instancia de @c Tablero.
     * @param ventana Ventana de destino.
     * @param fuente Fuente tipográfica para los números de las fichas.
     * @param tablero Estado del tablero a dibujar.
     * @param origen Esquina superior izquierda del tablero en píxeles.
     * @param tamanoCasilla Lado de cada casilla en píxeles (debe ser mayor que @c 0).
     * @param resaltada Índice (@c 0..8) con borde amarillo de pista, o @c -1.
     * @param seleccionada Índice (@c 0..8) con borde naranja de selección, o @c -1.
     * @throws std::invalid_argument Si @p tamanoCasilla es menor o igual a @c 0.
     */
    static void dibujar(sf::RenderWindow& ventana, const sf::Font& fuente,
                        const Tablero& tablero, sf::Vector2f origen, float tamanoCasilla,
                        int resaltada = -1, int seleccionada = -1);

    /**
     * @brief Determina el índice de casilla (@c 0..8) correspondiente a @p punto.
     * @param origen Esquina superior izquierda del tablero.
     * @param tamanoCasilla Lado de cada casilla en píxeles.
     * @param punto Coordenadas del cursor en la ventana.
     * @return Índice de casilla en @c [0, 8], o @c -1 si está fuera del tablero.
     */
    static int obtenerPosicionEnPunto(sf::Vector2f origen, float tamanoCasilla, sf::Vector2f punto);
};

/**
 * @brief Sintetiza y reproduce efectos de audio del juego mediante SFML.
 *
 * Genera ondas senoidales en memoria sin depender de archivos externos.
 * Si no hay dispositivo de audio disponible, el juego continúa sin fallar.
 */
class GestorSonido {
public:
    /**
     * @brief Genera los buffers y sonidos de clic, pista, error y victoria.
     */
    GestorSonido();

    GestorSonido(const GestorSonido&) = delete;
    GestorSonido& operator=(const GestorSonido&) = delete;

    /**
     * @brief Reproduce el efecto de sonido al mover una ficha.
     */
    void reproducirClic();

    /**
     * @brief Reproduce el efecto de sonido al solicitar una pista.
     */
    void reproducirPista();

    /**
     * @brief Reproduce el efecto de sonido ante una acción inválida.
     */
    void reproducirError();

    /**
     * @brief Reproduce el efecto de sonido al completar el tablero objetivo.
     */
    void reproducirVictoria();

private:
    sf::SoundBuffer bufferClic_;          
    sf::SoundBuffer bufferPista_;        
    sf::SoundBuffer bufferError_;        
    sf::SoundBuffer bufferVictoria_;    
    std::unique_ptr<sf::Sound> sonidoClic_;   
    std::unique_ptr<sf::Sound> sonidoPista_;    
    std::unique_ptr<sf::Sound> sonidoError_;   
    std::unique_ptr<sf::Sound> sonidoVictoria_; 

    /**
     * @brief Construye un @c sf::Sound a partir de una secuencia de frecuencias.
     * @param[out] buffer Buffer donde se cargan las muestras PCM generadas.
     * @param frecuencias Arreglo de frecuencias en Hz.
     * @param cantidadNotas Número de notas en @p frecuencias (mayor que @c 0).
     * @param segundosPorNota Duración de cada nota en segundos (mayor que @c 0).
     * @return Puntero único a @c sf::Sound, o @c nullptr si falla la carga de audio.
     * @throws std::invalid_argument Si los parámetros de entrada no son válidos.
     */
    static std::unique_ptr<sf::Sound> crearSonido(sf::SoundBuffer& buffer, const float* frecuencias,
                                                  int cantidadNotas, float segundosPorNota);

    /**
     * @brief Reproduce un sonido de forma segura si existe.
     * @param sonido Puntero único al sonido a reproducir.
     */
    static void reproducir(const std::unique_ptr<sf::Sound>& sonido);
};

#endif