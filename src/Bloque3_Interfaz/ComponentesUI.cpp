/**
 * @file ComponentesUI.cpp
 * @brief Implementación de Boton, Texto, VistaTablero y GestorSonido.
 */

#include "ComponentesUI.h"
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

Boton::Boton(const std::string& texto, float x, float y, float ancho, float alto)
    : texto_(texto), area_({x, y}, {ancho, alto}), activo_(true) {
    if (ancho <= 0.0f || alto <= 0.0f) {
        throw std::invalid_argument("Las dimensiones del boton deben ser mayores que 0");
    }
}

void Boton::establecerTexto(const std::string& texto) {
    texto_ = texto;
}

void Boton::establecerActivo(bool activo) {
    activo_ = activo;
}

bool Boton::fueTocado(sf::Vector2f punto) const {
    return activo_ && area_.contains(punto);
}

/**
 * @details Dibuja el rectángulo del botón con un color distinto si está desactivado
 * o si el cursor se encuentra encima, y centra el texto dentro del área.
 */
void Boton::dibujar(sf::RenderWindow& ventana, const sf::Font& fuente, sf::Vector2f raton) const {
    sf::RectangleShape fondo(area_.size);
    fondo.setPosition(area_.position);

    if (!activo_) {
        fondo.setFillColor(sf::Color(60, 60, 60));
    } else if (area_.contains(raton)) {
        fondo.setFillColor(sf::Color(90, 150, 210));
    } else {
        fondo.setFillColor(sf::Color(60, 110, 170));
    }
    ventana.draw(fondo);

    sf::Text texto(fuente, texto_, 20);
    texto.setFillColor(activo_ ? sf::Color::White : sf::Color(130, 130, 130));
    sf::FloatRect limites = texto.getLocalBounds();
    texto.setOrigin({limites.position.x + limites.size.x / 2.0f,
                       limites.position.y + limites.size.y / 2.0f});
    texto.setPosition({area_.position.x + area_.size.x / 2.0f,
                         area_.position.y + area_.size.y / 2.0f});
    ventana.draw(texto);
}

void Texto::dibujar(sf::RenderWindow& ventana, const sf::Font& fuente, const std::string& contenido,
                    float x, float y, unsigned tamano, sf::Color color) {
    sf::Text texto(fuente, contenido, tamano);
    texto.setFillColor(color);
    texto.setPosition({x, y});
    ventana.draw(texto);
}

/**
 * @details Recorre las 9 casillas en orden de filas, aplica margen entre ellas,
 * resalta opcionalmente una casilla de pista o selección y centra el número de ficha.
 */
void VistaTablero::dibujar(sf::RenderWindow& ventana, const sf::Font& fuente,
                           const int (&valores)[Tablero::TOTAL_CASILLAS],
                           sf::Vector2f origen, float tamanoCasilla,
                           int resaltada, int seleccionada) {
    if (tamanoCasilla <= 0.0f) {
        throw std::invalid_argument("El tamano de casilla debe ser mayor que 0");
    }

    const float margen = 4.0f;
    float lado = tamanoCasilla - margen;

    for (int i = 0; i < Tablero::TOTAL_CASILLAS; i++) {
        sf::Vector2f posicion(origen.x + (i % Tablero::LADO) * tamanoCasilla,
                              origen.y + (i / Tablero::LADO) * tamanoCasilla);

        sf::RectangleShape casilla({lado, lado});
        casilla.setPosition(posicion);

        if (valores[i] == 0) {
            casilla.setFillColor(sf::Color(45, 45, 50));
        } else {
            casilla.setFillColor(sf::Color(70, 130, 180));
        }

        if (i == resaltada) {
            casilla.setOutlineThickness(-5.0f);
            casilla.setOutlineColor(sf::Color(255, 220, 0));
        } else if (i == seleccionada) {
            casilla.setOutlineThickness(-5.0f);
            casilla.setOutlineColor(sf::Color(255, 140, 0));
        }
        ventana.draw(casilla);

        if (valores[i] != 0) {
            sf::Text numero(fuente, std::to_string(valores[i]),
                            static_cast<unsigned>(lado * 0.5f));
            numero.setFillColor(sf::Color::White);
            sf::FloatRect limites = numero.getLocalBounds();
            numero.setOrigin({limites.position.x + limites.size.x / 2.0f,
                              limites.position.y + limites.size.y / 2.0f});
            numero.setPosition({posicion.x + lado / 2.0f, posicion.y + lado / 2.0f});
            ventana.draw(numero);
        }
    }
}

void VistaTablero::dibujar(sf::RenderWindow& ventana, const sf::Font& fuente,
                           const Tablero& tablero, sf::Vector2f origen, float tamanoCasilla,
                           int resaltada, int seleccionada) {
    int valores[Tablero::TOTAL_CASILLAS];
    for (int i = 0; i < Tablero::TOTAL_CASILLAS; i++) {
        valores[i] = tablero.obtenerValor(i);
    }
    dibujar(ventana, fuente, valores, origen, tamanoCasilla, resaltada, seleccionada);
}

int VistaTablero::obtenerPosicionEnPunto(sf::Vector2f origen, float tamanoCasilla, sf::Vector2f punto) {
    if (tamanoCasilla <= 0.0f) {
        return -1;
    }

    float x = punto.x - origen.x;
    float y = punto.y - origen.y;
    float total = tamanoCasilla * Tablero::LADO;

    if (x < 0 || y < 0 || x >= total || y >= total) {
        return -1;
    }
    return static_cast<int>(y / tamanoCasilla) * Tablero::LADO +
           static_cast<int>(x / tamanoCasilla);
}

/**
 * @details Sintetiza muestras PCM de 16 bits con decaimiento lineal por nota
 * para evitar chasquidos y carga el resultado en @p buffer.
 */
std::unique_ptr<sf::Sound> GestorSonido::crearSonido(sf::SoundBuffer& buffer, const float* frecuencias,
                                                     int cantidadNotas, float segundosPorNota) {
    if (frecuencias == nullptr || cantidadNotas <= 0 || segundosPorNota <= 0.0f) {
        throw std::invalid_argument("Parametros invalidos para generar sonido");
    }

    constexpr unsigned int frecuenciaMuestreo = 44100;
    constexpr float pi = 3.14159265f;
    const int muestrasPorNota = static_cast<int>(segundosPorNota * frecuenciaMuestreo);
    std::vector<std::int16_t> muestras;
    if (muestrasPorNota > 0) {
        muestras.reserve(static_cast<std::size_t>(cantidadNotas) *
                         static_cast<std::size_t>(muestrasPorNota));
    }

    for (int nota = 0; nota < cantidadNotas; nota++) {
        for (int i = 0; i < muestrasPorNota; i++) {
            float volumen = 1.0f - static_cast<float>(i) / muestrasPorNota;
            float tiempo = static_cast<float>(i) / frecuenciaMuestreo;
            float valor = std::sin(2.0f * pi * frecuencias[nota] * tiempo) * volumen * 0.4f;
            muestras.push_back(static_cast<std::int16_t>(valor * 32767));
        }
    }

    if (muestras.empty() ||
        !buffer.loadFromSamples(muestras.data(), muestras.size(), 1, frecuenciaMuestreo,
                                {sf::SoundChannel::Mono})) {
        return nullptr;
    }
    return std::make_unique<sf::Sound>(buffer);
}

GestorSonido::GestorSonido() {
    const float clic[] = {660.0f};
    const float pista[] = {880.0f, 1100.0f};
    const float error[] = {220.0f};
    const float victoria[] = {523.0f, 659.0f, 784.0f, 1047.0f};

    sonidoClic_ = crearSonido(bufferClic_, clic, 1, 0.06f);
    sonidoPista_ = crearSonido(bufferPista_, pista, 2, 0.10f);
    sonidoError_ = crearSonido(bufferError_, error, 1, 0.15f);
    sonidoVictoria_ = crearSonido(bufferVictoria_, victoria, 4, 0.18f);
}

void GestorSonido::reproducir(const std::unique_ptr<sf::Sound>& sonido) {
    if (sonido) {
        try {
            sonido->play();
        } catch (...) {
            // Si el dispositivo de audio falla en tiempo de ejecucion, se ignora sin detener el juego.
        }
    }
}

void GestorSonido::reproducirClic() {
    reproducir(sonidoClic_);
}

void GestorSonido::reproducirPista() {
    reproducir(sonidoPista_);
}

void GestorSonido::reproducirError() {
    reproducir(sonidoError_);
}

void GestorSonido::reproducirVictoria() {
    reproducir(sonidoVictoria_);
}