/**
 * @file Aplicacion.cpp
 * @brief Implementación de la clase Aplicacion.
 */

#include "Aplicacion.h"
#include "Pantallas.h"
#include <optional>
#include <stdexcept>
#include <utility>

/**
 * @details Configura la ventana con límite de 60 FPS, recorre las rutas de
 * fuentes candidatas hasta cargar una válida y construye @c PantallaMenu.
 */
Aplicacion::Aplicacion()
    : ventana_(sf::VideoMode({ANCHO, ALTO}), "Puzzle 8 - A*"),
      solucionador_(heuristica_) {
    ventana_.setFramerateLimit(60);

    const char* rutas[] = {
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };

    bool fuenteCargada = false;
    for (const char* ruta : rutas) {
        if (fuente_.openFromFile(ruta)) {
            fuenteCargada = true;
            break;
        }
    }

    if (!fuenteCargada) {
        throw std::runtime_error("No se encontro ninguna fuente para mostrar texto");
    }

    pantallaActual_ = std::make_unique<PantallaMenu>(*this);
}

/**
 * @details Procesa los eventos de ventana y de la pantalla activa, actualiza el
 * estado, dibuja el fotograma y aplica @c pantallaPendiente_ al final de cada vuelta.
 */
void Aplicacion::ejecutar() {
    while (ventana_.isOpen()) {
        while (const std::optional evento = ventana_.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana_.close();
            } else if (pantallaActual_) {
                pantallaActual_->manejarEvento(*evento);
            }
        }

        if (!ventana_.isOpen()) {
            break;
        }

        if (pantallaActual_) {
            pantallaActual_->actualizar();

            ventana_.clear(sf::Color(30, 30, 36));
            pantallaActual_->dibujar(ventana_);
            ventana_.display();
        }

        if (pantallaPendiente_) {
            pantallaActual_ = std::move(pantallaPendiente_);
        }
    }
}

void Aplicacion::cambiarPantalla(std::unique_ptr<Pantalla> nueva) {
    if (!nueva) {
        throw std::invalid_argument("La nueva pantalla no puede ser nula");
    }
    pantallaPendiente_ = std::move(nueva);
}

void Aplicacion::cerrar() {
    ventana_.close();
}

const sf::Font& Aplicacion::obtenerFuente() const {
    return fuente_;
}

GestorSonido& Aplicacion::obtenerSonido() {
    return sonido_;
}

GestorPuntuaciones& Aplicacion::obtenerPuntuaciones() {
    return puntuaciones_;
}

Solucionador& Aplicacion::obtenerSolucionador() {
    return solucionador_;
}

const std::string& Aplicacion::obtenerAlias() const {
    return alias_;
}

void Aplicacion::establecerAlias(const std::string& alias) {
    alias_ = alias;
}