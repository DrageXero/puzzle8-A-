/**
 * @file PantallaInteligente.cpp
 * @brief Implementación de la clase PantallaInteligente.
 */

#include "PantallaInteligente.h"
#include "Aplicacion.h"
#include "ComponentesUI.h"
#include "Pantallas.h"
#include "ReglasJuego.h"
#include <stdexcept>

namespace {
    const sf::Vector2f ORIGEN_INICIO(40.0f, 120.0f);   
    const sf::Vector2f ORIGEN_META(40.0f, 380.0f);  
    const sf::Vector2f ORIGEN_SOLUCION(310.0f, 120.0f);
    constexpr float CASILLA_CHICA = 72.0f;          
    constexpr float CASILLA_GRANDE = 120.0f;         
    constexpr float SEGUNDOS_POR_PASO = 0.7f;          
}

PantallaInteligente::PantallaInteligente(Aplicacion& aplicacion)
    : Pantalla(aplicacion),
      tableroSeleccionado_(-1),
      posicionSeleccionada_(-1),
      haySolucion_(false),
      pasoActual_(0),
      automatico_(false),
      botonAleatorio_("Inicio aleatorio", 720, 120, 200, 44),
      botonMetaEstandar_("Meta estandar", 720, 172, 200, 44),
      botonResolver_("Resolver", 720, 240, 200, 44),
      botonAnterior_("< Anterior", 720, 300, 200, 44),
      botonSiguiente_("Siguiente >", 720, 352, 200, 44),
      botonAutomatico_("Auto", 720, 404, 200, 44),
      botonMenu_("Volver al menu", 720, 540, 200, 44) {
    Tablero metaEstandar;
    for (int i = 0; i < Tablero::TOTAL_CASILLAS; i++) {
        meta_[i] = metaEstandar.obtenerValor(i);
    }
    ponerInicioAleatorio();
    mensaje_ = "Toca dos fichas de Inicio o Meta para intercambiarlas";
}

void PantallaInteligente::ponerInicioAleatorio() {
    Tablero meta(meta_);
    Tablero inicio = GeneradorTableros::crearAleatorio(meta);
    for (int i = 0; i < Tablero::TOTAL_CASILLAS; i++) {
        inicio_[i] = inicio.obtenerValor(i);
    }
    descartarSolucion();
}

void PantallaInteligente::descartarSolucion() {
    solucion_.limpiar();
    haySolucion_ = false;
    automatico_ = false;
    pasoActual_ = 0;
    tableroSeleccionado_ = -1;
    posicionSeleccionada_ = -1;
}

/**
 * @details Si no hay una casilla seleccionada en el mismo tablero, selecciona
 * @p posicion; si ya había otra casilla seleccionada en el mismo tablero,
 * intercambia ambos valores e invalida cualquier solución previa.
 */
void PantallaInteligente::tocarFicha(int tablero, int posicion) {
    if (tablero != 0 && tablero != 1) {
        throw std::invalid_argument("El identificador de tablero debe ser 0 (inicio) o 1 (meta)");
    }
    if (posicion < 0 || posicion >= Tablero::TOTAL_CASILLAS) {
        throw std::out_of_range("Posicion de ficha fuera del rango valido (0..8)");
    }

    int* valores = (tablero == 0) ? inicio_ : meta_;

    if (posicionSeleccionada_ < 0 || tableroSeleccionado_ != tablero) {
        tableroSeleccionado_ = tablero;
        posicionSeleccionada_ = posicion;
        return;
    }

    if (posicionSeleccionada_ != posicion) {
        int auxiliar = valores[posicion];
        valores[posicion] = valores[posicionSeleccionada_];
        valores[posicionSeleccionada_] = auxiliar;
        descartarSolucion();
        mensaje_ = "Tablero modificado. Pulsa Resolver";
        return;
    }

    tableroSeleccionado_ = -1;
    posicionSeleccionada_ = -1;
}

/**
 * @details Valida ambos tableros construyendo instancias de @c Tablero, comprueba
 * si ya son idénticos o si son alcanzables y, si hay solución, inicializa
 * @c reproduccion_ en el estado inicial con @c pasoActual_ en @c 0.
 */
void PantallaInteligente::resolver() {
    descartarSolucion();

    try {
        Tablero inicio(inicio_);
        Tablero meta(meta_);

        if (inicio == meta) {
            mensaje_ = "El inicio y la meta ya son iguales";
            return;
        }

        if (!aplicacion_.obtenerSolucionador().resolver(inicio, meta, solucion_)) {
            mensaje_ = "Sin solucion: este inicio no puede llegar a esta meta";
            aplicacion_.obtenerSonido().reproducirError();
            return;
        }

        haySolucion_ = true;
        reproduccion_ = inicio;
        mensaje_ = "Solucion encontrada: " + std::to_string(solucion_.obtenerCantidad()) +
                   " movimientos (" +
                   std::to_string(aplicacion_.obtenerSolucionador().obtenerEstadosExplorados()) +
                   " estados explorados)";
        aplicacion_.obtenerSonido().reproducirPista();
    } catch (const std::exception& error) {
        mensaje_ = std::string("Error: ") + error.what();
    }
}

/**
 * @details Reconstruye el tablero desde @c inicio_ y aplica secuencialmente los
 * primeros @p paso movimientos almacenados en @c solucion_.
 */
void PantallaInteligente::irAPaso(int paso) {
    if (paso < 0 || paso > solucion_.obtenerCantidad()) {
        throw std::out_of_range("El numero de paso esta fuera del rango de la solucion");
    }

    reproduccion_ = Tablero(inicio_);
    for (int i = 0; i < paso; i++) {
        if (!reproduccion_.mover(solucion_.obtenerMovimiento(i))) {
            throw std::logic_error("Movimiento invalido al reproducir la solucion");
        }
    }
    pasoActual_ = paso;
    aplicacion_.obtenerSonido().reproducirClic();
}

void PantallaInteligente::manejarEvento(const sf::Event& evento) {
    const auto* clic = evento.getIf<sf::Event::MouseButtonPressed>();
    if (clic == nullptr || clic->button != sf::Mouse::Button::Left) {
        return;
    }
    sf::Vector2f punto(static_cast<float>(clic->position.x),
                       static_cast<float>(clic->position.y));

    if (botonMenu_.fueTocado(punto)) {
        aplicacion_.cambiarPantalla(std::make_unique<PantallaMenu>(aplicacion_));
    } else if (botonAleatorio_.fueTocado(punto)) {
        ponerInicioAleatorio();
        mensaje_ = "Nuevo inicio aleatorio. Pulsa Resolver";
    } else if (botonMetaEstandar_.fueTocado(punto)) {
        Tablero metaEstandar;
        for (int i = 0; i < Tablero::TOTAL_CASILLAS; i++) {
            meta_[i] = metaEstandar.obtenerValor(i);
        }
        descartarSolucion();
        mensaje_ = "Meta restablecida: 1 2 3 / 4 5 6 / 7 8 _";
    } else if (botonResolver_.fueTocado(punto)) {
        resolver();
    } else if (botonSiguiente_.fueTocado(punto) && haySolucion_ &&
               pasoActual_ < solucion_.obtenerCantidad()) {
        automatico_ = false;
        irAPaso(pasoActual_ + 1);
    } else if (botonAnterior_.fueTocado(punto) && haySolucion_ && pasoActual_ > 0) {
        automatico_ = false;
        irAPaso(pasoActual_ - 1);
    } else if (botonAutomatico_.fueTocado(punto) && haySolucion_) {
        if (pasoActual_ >= solucion_.obtenerCantidad()) {
            irAPaso(0);
        }
        automatico_ = !automatico_;
        reloj_.restart();
    } else {
        int posicion = VistaTablero::obtenerPosicionEnPunto(ORIGEN_INICIO, CASILLA_CHICA, punto);
        if (posicion >= 0) {
            tocarFicha(0, posicion);
            return;
        }
        posicion = VistaTablero::obtenerPosicionEnPunto(ORIGEN_META, CASILLA_CHICA, punto);
        if (posicion >= 0) {
            tocarFicha(1, posicion);
        }
    }
}

void PantallaInteligente::actualizar() {
    if (!automatico_ || !haySolucion_ ||
        reloj_.getElapsedTime().asSeconds() < SEGUNDOS_POR_PASO) {
        return;
    }

    reloj_.restart();
    if (pasoActual_ < solucion_.obtenerCantidad()) {
        irAPaso(pasoActual_ + 1);
    }

    if (pasoActual_ >= solucion_.obtenerCantidad()) {
        automatico_ = false;
        aplicacion_.obtenerSonido().reproducirVictoria();
    }
}

void PantallaInteligente::dibujar(sf::RenderWindow& ventana) {
    const sf::Font& fuente = aplicacion_.obtenerFuente();
    sf::Vector2i posicionRaton = sf::Mouse::getPosition(ventana);
    sf::Vector2f raton(static_cast<float>(posicionRaton.x), static_cast<float>(posicionRaton.y));

    Texto::dibujar(ventana, fuente, "MODO INTELIGENTE", 40, 25, 32);

    Texto::dibujar(ventana, fuente, "Inicio", 40, 92, 22);
    VistaTablero::dibujar(ventana, fuente, inicio_, ORIGEN_INICIO, CASILLA_CHICA, -1,
                          tableroSeleccionado_ == 0 ? posicionSeleccionada_ : -1);

    Texto::dibujar(ventana, fuente, "Meta", 40, 352, 22);
    VistaTablero::dibujar(ventana, fuente, meta_, ORIGEN_META, CASILLA_CHICA, -1,
                          tableroSeleccionado_ == 1 ? posicionSeleccionada_ : -1);

    Texto::dibujar(ventana, fuente, "Solucion paso a paso", 310, 92, 22);
    if (haySolucion_) {
        VistaTablero::dibujar(ventana, fuente, reproduccion_, ORIGEN_SOLUCION, CASILLA_GRANDE);
        Texto::dibujar(ventana, fuente,
                       "Paso " + std::to_string(pasoActual_) + " de " +
                           std::to_string(solucion_.obtenerCantidad()),
                       310, 490, 22, sf::Color(120, 230, 120));
    } else {
        sf::RectangleShape vacio({CASILLA_GRANDE * 3, CASILLA_GRANDE * 3});
        vacio.setPosition(ORIGEN_SOLUCION);
        vacio.setFillColor(sf::Color(40, 40, 46));
        ventana.draw(vacio);
        Texto::dibujar(ventana, fuente, "Pulsa Resolver", 400, 285, 22, sf::Color(130, 130, 140));
    }

    Texto::dibujar(ventana, fuente, mensaje_, 40, 595, 18, sf::Color(255, 210, 90));

    botonSiguiente_.establecerActivo(haySolucion_ && pasoActual_ < solucion_.obtenerCantidad());
    botonAnterior_.establecerActivo(haySolucion_ && pasoActual_ > 0);
    botonAutomatico_.establecerActivo(haySolucion_);
    botonAutomatico_.establecerTexto(automatico_ ? "Pausa" : "Auto");

    botonAleatorio_.dibujar(ventana, fuente, raton);
    botonMetaEstandar_.dibujar(ventana, fuente, raton);
    botonResolver_.dibujar(ventana, fuente, raton);
    botonAnterior_.dibujar(ventana, fuente, raton);
    botonSiguiente_.dibujar(ventana, fuente, raton);
    botonAutomatico_.dibujar(ventana, fuente, raton);
    botonMenu_.dibujar(ventana, fuente, raton);
}