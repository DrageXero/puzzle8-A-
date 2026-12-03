/**
 * @file Pantallas.cpp
 * @brief Implementación de PantallaMenu y PantallaPuntuaciones.
 */

#include "Pantallas.h"
#include "Aplicacion.h"
#include "ComponentesUI.h"
#include "PantallaInteligente.h"
#include "PantallaJuego.h"
#include "ReglasJuego.h"
#include <cctype>
#include <memory>
#include <stdexcept>

PantallaMenu::PantallaMenu(Aplicacion& aplicacion)
    : Pantalla(aplicacion),
      alias_(aplicacion.obtenerAlias()),
      botonNivel1_("Modo manual - Nivel 1 (libre)", 290, 200, 380, 52),
      botonNivel2_("Modo manual - Nivel 2 (desafio)", 290, 265, 380, 52),
      botonInteligente_("Modo inteligente", 290, 330, 380, 52),
      botonPuntuaciones_("Puntuaciones", 290, 395, 380, 52),
      botonSalir_("Salir", 290, 460, 380, 52) {}

bool PantallaMenu::validarAlias() {
    if (alias_.empty()) {
        mensaje_ = "Escribe un alias para jugar (letras, numeros o _)";
        aplicacion_.obtenerSonido().reproducirError();
        return false;
    }
    aplicacion_.establecerAlias(alias_);
    return true;
}

/**
 * @details Acepta caracteres ASCII alfanuméricos o guion bajo hasta un máximo de
 * 12 caracteres, permite borrar con Retroceso y gestiona los clics en botones.
 */
void PantallaMenu::manejarEvento(const sf::Event& evento) {
    if (const auto* texto = evento.getIf<sf::Event::TextEntered>()) {
        char32_t letra = texto->unicode;
        bool permitida = letra < 128 &&
                         (std::isalnum(static_cast<unsigned char>(letra)) || letra == '_');
        if (permitida && alias_.size() < 12) {
            alias_ += static_cast<char>(letra);
            mensaje_.clear();
        }
    } else if (const auto* tecla = evento.getIf<sf::Event::KeyPressed>()) {
        if (tecla->code == sf::Keyboard::Key::Backspace && !alias_.empty()) {
            alias_.pop_back();
        }
    } else if (const auto* clic = evento.getIf<sf::Event::MouseButtonPressed>()) {
        if (clic->button != sf::Mouse::Button::Left) {
            return;
        }
        sf::Vector2f punto(static_cast<float>(clic->position.x),
                           static_cast<float>(clic->position.y));

        if (botonNivel1_.fueTocado(punto) && validarAlias()) {
            aplicacion_.cambiarPantalla(
                std::make_unique<PantallaJuego>(aplicacion_, std::make_unique<NivelLibre>()));
        } else if (botonNivel2_.fueTocado(punto) && validarAlias()) {
            aplicacion_.cambiarPantalla(
                std::make_unique<PantallaJuego>(aplicacion_, std::make_unique<NivelDesafio>()));
        } else if (botonInteligente_.fueTocado(punto)) {
            aplicacion_.cambiarPantalla(std::make_unique<PantallaInteligente>(aplicacion_));
        } else if (botonPuntuaciones_.fueTocado(punto)) {
            aplicacion_.cambiarPantalla(std::make_unique<PantallaPuntuaciones>(aplicacion_));
        } else if (botonSalir_.fueTocado(punto)) {
            aplicacion_.cerrar();
        }
    }
}

void PantallaMenu::dibujar(sf::RenderWindow& ventana) {
    const sf::Font& fuente = aplicacion_.obtenerFuente();
    sf::Vector2i posicionRaton = sf::Mouse::getPosition(ventana);
    sf::Vector2f raton(static_cast<float>(posicionRaton.x), static_cast<float>(posicionRaton.y));

    Texto::dibujar(ventana, fuente, "PUZZLE 8", 370, 30, 52);
    Texto::dibujar(ventana, fuente, "Algoritmo A* con distancia Manhattan", 305, 95, 20,
                   sf::Color(170, 170, 180));

    Texto::dibujar(ventana, fuente, "Alias:", 290, 143, 22);
    sf::RectangleShape cuadro({280, 40});
    cuadro.setPosition({390, 138});
    cuadro.setFillColor(sf::Color(50, 50, 58));
    cuadro.setOutlineThickness(2);
    cuadro.setOutlineColor(sf::Color(90, 150, 210));
    ventana.draw(cuadro);
    Texto::dibujar(ventana, fuente, alias_ + "_", 398, 143, 22);

    botonNivel1_.dibujar(ventana, fuente, raton);
    botonNivel2_.dibujar(ventana, fuente, raton);
    botonInteligente_.dibujar(ventana, fuente, raton);
    botonPuntuaciones_.dibujar(ventana, fuente, raton);
    botonSalir_.dibujar(ventana, fuente, raton);

    Texto::dibujar(ventana, fuente, mensaje_, 290, 530, 20, sf::Color(255, 120, 120));
}

PantallaPuntuaciones::PantallaPuntuaciones(Aplicacion& aplicacion)
    : Pantalla(aplicacion), botonVolver_("Volver al menu", 380, 570, 200, 46) {
    aplicacion_.obtenerPuntuaciones().ordenarDeMayorAMenor();
}

void PantallaPuntuaciones::manejarEvento(const sf::Event& evento) {
    if (const auto* clic = evento.getIf<sf::Event::MouseButtonPressed>()) {
        sf::Vector2f punto(static_cast<float>(clic->position.x),
                           static_cast<float>(clic->position.y));
        if (clic->button == sf::Mouse::Button::Left && botonVolver_.fueTocado(punto)) {
            aplicacion_.cambiarPantalla(std::make_unique<PantallaMenu>(aplicacion_));
        }
    }
}

/**
 * @details Ordena y muestra hasta 12 registros de puntuación con su posición,
 * alias, puntaje y fecha de la última partida; si no hay registros, muestra un aviso.
 */
void PantallaPuntuaciones::dibujar(sf::RenderWindow& ventana) {
    const sf::Font& fuente = aplicacion_.obtenerFuente();
    sf::Vector2i posicionRaton = sf::Mouse::getPosition(ventana);
    sf::Vector2f raton(static_cast<float>(posicionRaton.x), static_cast<float>(posicionRaton.y));
    GestorPuntuaciones& puntuaciones = aplicacion_.obtenerPuntuaciones();

    Texto::dibujar(ventana, fuente, "PUNTUACIONES", 340, 25, 40);
    Texto::dibujar(ventana, fuente, "#", 190, 95, 22, sf::Color(170, 170, 180));
    Texto::dibujar(ventana, fuente, "Jugador", 250, 95, 22, sf::Color(170, 170, 180));
    Texto::dibujar(ventana, fuente, "Puntos", 520, 95, 22, sf::Color(170, 170, 180));
    Texto::dibujar(ventana, fuente, "Ultima partida", 650, 95, 22, sf::Color(170, 170, 180));

    if (puntuaciones.obtenerCantidad() == 0) {
        Texto::dibujar(ventana, fuente, "Todavia no hay puntuaciones. Gana una partida manual.", 220,
                       250, 22);
    }

    int mostrados = puntuaciones.obtenerCantidad() < 12 ? puntuaciones.obtenerCantidad() : 12;
    for (int i = 0; i < mostrados; i++) {
        try {
            const RegistroPuntuacion& registro = puntuaciones.obtener(i);
            float y = 135.0f + i * 35.0f;
            Texto::dibujar(ventana, fuente, std::to_string(i + 1), 190, y, 22);
            Texto::dibujar(ventana, fuente, registro.alias, 250, y, 22);
            Texto::dibujar(ventana, fuente, std::to_string(registro.puntos), 520, y, 22);
            Texto::dibujar(ventana, fuente, registro.fecha, 650, y, 22);
        } catch (const std::out_of_range&) {
            break;
        }
    }

    botonVolver_.dibujar(ventana, fuente, raton);
}