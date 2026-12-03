/**
 * @file PantallaJuego.cpp
 * @brief Implementación de la clase PantallaJuego.
 */

#include "PantallaJuego.h"
#include "Aplicacion.h"
#include "ComponentesUI.h"
#include "Pantallas.h"
#include "ReglasJuego.h"
#include <stdexcept>
#include <utility>

namespace {
    const sf::Vector2f ORIGEN_TABLERO(50.0f, 110.0f);
    constexpr float TAMANO_CASILLA = 150.0f;        
}

PantallaJuego::PantallaJuego(Aplicacion& aplicacion, std::unique_ptr<Nivel> nivel)
    : Pantalla(aplicacion),
      nivel_(std::move(nivel)),
      movimientos_(0),
      pistas_(0),
      limiteMovimientos_(-1),
      posicionPista_(-1),
      terminado_(false),
      botonPista_("Pista", 560, 440, 340, 48),
      botonNuevo_("Juego nuevo", 560, 498, 340, 48),
      botonMenu_("Volver al menu", 560, 556, 340, 48) {
    if (!nivel_) {
        throw std::invalid_argument("El nivel de juego no puede ser nulo");
    }
    iniciarJuegoNuevo();
}

/**
 * @details Obtiene un tablero inicial aleatorio resoluble, calcula la longitud de
 * la solución óptima para fijar @c limiteMovimientos_ según @c nivel_ y restablece
 * los contadores y estados de la partida.
 */
void PantallaJuego::iniciarJuegoNuevo() {
    actual_ = GeneradorTableros::crearAleatorio(meta_);
    movimientos_ = 0;
    pistas_ = 0;
    posicionPista_ = -1;
    terminado_ = false;
    mensaje_ = "Toca una ficha junto al hueco para moverla";

    Solucion solucion;
    aplicacion_.obtenerSolucionador().resolver(actual_, meta_, solucion);
    limiteMovimientos_ = nivel_->calcularLimiteMovimientos(solucion.obtenerCantidad());
}

/**
 * @details Verifica si quedan pistas disponibles según el nivel, consulta la
 * jugada sugerida al solucionador y calcula la casilla de la ficha a mover.
 */
void PantallaJuego::pedirPista() {
    int maximo = nivel_->obtenerMaximoPistas();
    if (maximo >= 0 && pistas_ >= maximo) {
        mensaje_ = "Ya no te quedan pistas en este nivel";
        aplicacion_.obtenerSonido().reproducirError();
        return;
    }

    try {
        Tablero::Direccion direccion = Tablero::Direccion::ARRIBA;
        if (!aplicacion_.obtenerSolucionador().sugerirJugada(actual_, meta_, direccion)) {
            mensaje_ = "No hay jugada que sugerir";
            return;
        }

        posicionPista_ = Solucionador::obtenerPosicionFichaAMover(actual_, direccion);
        pistas_++;
        mensaje_ = "Pista: mueve la ficha resaltada";
        aplicacion_.obtenerSonido().reproducirPista();
    } catch (const std::exception& error) {
        mensaje_ = std::string("Error al obtener pista: ") + error.what();
        aplicacion_.obtenerSonido().reproducirError();
    }
}

/**
 * @details Intenta desplazar la ficha en @p posicion; si es válido, actualiza el
 * contador de movimientos y comprueba si se alcanzó @p meta_ o el límite de pasos.
 */
void PantallaJuego::intentarMoverFicha(int posicion) {
    try {
        if (!actual_.moverFichaEnPosicionMouse(posicion)) {
            mensaje_ = "Esa ficha no esta junto al hueco";
            aplicacion_.obtenerSonido().reproducirError();
            return;
        }

        movimientos_++;
        posicionPista_ = -1;
        aplicacion_.obtenerSonido().reproducirClic();

        if (actual_ == meta_) {
            terminado_ = true;
            int puntos = nivel_->calcularPuntaje(movimientos_, pistas_);
            aplicacion_.obtenerPuntuaciones().acumularPuntos(aplicacion_.obtenerAlias(), puntos);
            mensaje_ = "Ganaste! +" + std::to_string(puntos) + " puntos";
            aplicacion_.obtenerSonido().reproducirVictoria();
        } else if (limiteMovimientos_ >= 0 && movimientos_ >= limiteMovimientos_) {
            terminado_ = true;
            mensaje_ = "Perdiste: llegaste al limite de movimientos";
            aplicacion_.obtenerSonido().reproducirError();
        } else {
            mensaje_ = "";
        }
    } catch (const std::exception& error) {
        mensaje_ = std::string("Error al mover ficha: ") + error.what();
        aplicacion_.obtenerSonido().reproducirError();
    }
}

void PantallaJuego::manejarEvento(const sf::Event& evento) {
    const auto* clic = evento.getIf<sf::Event::MouseButtonPressed>();
    if (clic == nullptr || clic->button != sf::Mouse::Button::Left) {
        return;
    }
    sf::Vector2f punto(static_cast<float>(clic->position.x),
                       static_cast<float>(clic->position.y));

    if (botonMenu_.fueTocado(punto)) {
        aplicacion_.cambiarPantalla(std::make_unique<PantallaMenu>(aplicacion_));
    } else if (botonNuevo_.fueTocado(punto)) {
        iniciarJuegoNuevo();
    } else if (botonPista_.fueTocado(punto) && !terminado_) {
        pedirPista();
    } else if (!terminado_) {
        int posicion = VistaTablero::obtenerPosicionEnPunto(ORIGEN_TABLERO, TAMANO_CASILLA, punto);
        if (posicion >= 0) {
            intentarMoverFicha(posicion);
        }
    }
}

void PantallaJuego::dibujar(sf::RenderWindow& ventana) {
    const sf::Font& fuente = aplicacion_.obtenerFuente();
    sf::Vector2i posicionRaton = sf::Mouse::getPosition(ventana);
    sf::Vector2f raton(static_cast<float>(posicionRaton.x), static_cast<float>(posicionRaton.y));

    Texto::dibujar(ventana, fuente, "MODO MANUAL - " + nivel_->obtenerNombre(), 50, 30, 30);
    Texto::dibujar(ventana, fuente, nivel_->obtenerDescripcion(), 50, 70, 18,
                   sf::Color(170, 170, 180));

    VistaTablero::dibujar(ventana, fuente, actual_, ORIGEN_TABLERO, TAMANO_CASILLA, posicionPista_);

    std::string limite = limiteMovimientos_ >= 0 ? std::to_string(limiteMovimientos_)
                                                 : "sin limite";
    int maximoPistas = nivel_->obtenerMaximoPistas();
    std::string pistasMaximas = maximoPistas >= 0 ? std::to_string(maximoPistas) : "ilimitadas";

    Texto::dibujar(ventana, fuente, "Jugador: " + aplicacion_.obtenerAlias(), 560, 120, 24);
    Texto::dibujar(ventana, fuente,
                   "Movimientos: " + std::to_string(movimientos_) + "  (limite: " + limite + ")",
                   560, 165, 22);
    Texto::dibujar(ventana, fuente,
                   "Pistas: " + std::to_string(pistas_) + "  (maximo: " + pistasMaximas + ")",
                   560, 205, 22);
    Texto::dibujar(ventana, fuente,
                   "Puntos acumulados: " +
                       std::to_string(aplicacion_.obtenerPuntuaciones().obtenerPuntosDe(
                           aplicacion_.obtenerAlias())),
                   560, 245, 22);

    sf::Color colorMensaje = (mensaje_.rfind("Ganaste", 0) == 0)
                                 ? sf::Color(120, 230, 120)
                                 : sf::Color(255, 210, 90);
    Texto::dibujar(ventana, fuente, mensaje_, 560, 330, 20, colorMensaje);

    botonPista_.establecerActivo(!terminado_);
    botonPista_.dibujar(ventana, fuente, raton);
    botonNuevo_.dibujar(ventana, fuente, raton);
    botonMenu_.dibujar(ventana, fuente, raton);
}