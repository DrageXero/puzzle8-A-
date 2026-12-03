/**
 * @file ReglasJuego.cpp
 * @brief Implementación de niveles, generador de tableros y gestor de puntuaciones.
 */

#include "ReglasJuego.h"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <stdexcept>

/**
 * @details Calcula la base @c 1000 - 10 * movimientos - 50 * pistas, la acota a
 * un mínimo de @c 100 puntos y la multiplica por @c obtenerMultiplicador().
 */
int Nivel::calcularPuntaje(int movimientos, int pistas) const {
    if (movimientos < 0 || pistas < 0) {
        throw std::invalid_argument("Movimientos y pistas deben ser mayores o iguales a 0");
    }

    int puntos = 1000 - movimientos * 10 - pistas * 50;
    if (puntos < 100) {
        puntos = 100;
    }
    return puntos * obtenerMultiplicador();
}

std::string NivelLibre::obtenerNombre() const {
    return "Nivel 1 (libre)";
}

std::string NivelLibre::obtenerDescripcion() const {
    return "Sin limite de movimientos y pistas ilimitadas";
}

int NivelLibre::calcularLimiteMovimientos(int) const {
    return -1;
}

int NivelLibre::obtenerMaximoPistas() const {
    return -1;
}

int NivelLibre::obtenerMultiplicador() const {
    return 1;
}

std::string NivelDesafio::obtenerNombre() const {
    return "Nivel 2 (desafio)";
}

std::string NivelDesafio::obtenerDescripcion() const {
    return "Limite de movimientos, 3 pistas y puntos x2";
}

int NivelDesafio::calcularLimiteMovimientos(int movimientosOptimos) const {
    return movimientosOptimos + 10;
}

int NivelDesafio::obtenerMaximoPistas() const {
    return 3;
}

int NivelDesafio::obtenerMultiplicador() const {
    return 2;
}

/**
 * @details Inicializa la semilla pseudoaleatoria una sola vez y aplica @p pasos
 * movimientos aleatorios partiendo de @p meta hasta obtener un tablero distinto.
 */
Tablero GeneradorTableros::crearAleatorio(const Tablero& meta, int pasos) {
    if (pasos <= 0) {
        throw std::invalid_argument("La cantidad de pasos debe ser mayor que 0");
    }

    static bool semillaLista = false;
    if (!semillaLista) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        semillaLista = true;
    }

    const Tablero::Direccion direcciones[4] = {
        Tablero::Direccion::ARRIBA,
        Tablero::Direccion::ABAJO,
        Tablero::Direccion::IZQUIERDA,
        Tablero::Direccion::DERECHA
    };

    Tablero tablero = meta;
    do {
        for (int i = 0; i < pasos; i++) {
            tablero.mover(direcciones[std::rand() % 4]);
        }
    } while (tablero == meta);

    return tablero;
}

GestorPuntuaciones::GestorPuntuaciones(const std::string& archivo)
    : registros_(nullptr), cantidad_(0), capacidad_(16), archivo_(archivo) {
    if (archivo_.empty()) {
        throw std::invalid_argument("El nombre del archivo de puntuaciones no puede estar vacio");
    }
    registros_ = new RegistroPuntuacion[capacidad_];
    cargar();
}

GestorPuntuaciones::~GestorPuntuaciones() {
    delete[] registros_;
}

/**
 * @details Lee cada línea con formato @c alias;puntos;fecha, ignora líneas mal
 * formadas o con puntajes negativos y reconstruye la lista en memoria.
 */
bool GestorPuntuaciones::cargar() {
    std::ifstream entrada(archivo_);
    if (!entrada.is_open()) {
        return false;
    }

    cantidad_ = 0;
    std::string linea;
    while (std::getline(entrada, linea)) {
        std::size_t p1 = linea.find(';');
        std::size_t p2 = (p1 == std::string::npos) ? std::string::npos : linea.find(';', p1 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos || p1 == 0) {
            continue;
        }

        try {
            RegistroPuntuacion registro;
            registro.alias = linea.substr(0, p1);
            registro.puntos = std::stoi(linea.substr(p1 + 1, p2 - p1 - 1));
            registro.fecha = linea.substr(p2 + 1);
            if (registro.puntos >= 0) {
                agregarRegistro(registro);
            }
        } catch (const std::exception&) {
            continue;
        }
    }
    return true;
}

bool GestorPuntuaciones::guardar() const {
    std::ofstream salida(archivo_);
    if (!salida.is_open()) {
        return false;
    }

    for (int i = 0; i < cantidad_; i++) {
        salida << registros_[i].alias << ';' << registros_[i].puntos << ';' << registros_[i].fecha
               << '\n';
    }
    return true;
}

void GestorPuntuaciones::acumularPuntos(const std::string& alias, int puntos) {
    if (alias.empty() || alias.find(';') != std::string::npos) {
        throw std::invalid_argument("Alias invalido");
    }
    if (puntos < 0) {
        throw std::invalid_argument("Los puntos no pueden ser negativos");
    }

    int posicion = buscar(alias);
    if (posicion >= 0) {
        registros_[posicion].puntos += puntos;
        registros_[posicion].fecha = obtenerFechaActual();
    } else {
        RegistroPuntuacion nuevo;
        nuevo.alias = alias;
        nuevo.puntos = puntos;
        nuevo.fecha = obtenerFechaActual();
        agregarRegistro(nuevo);
    }
    guardar();
}

/**
 * @details Aplica ordenamiento por inserción in-situ ordenando de mayor a menor
 * según el campo @c puntos de cada registro.
 */
void GestorPuntuaciones::ordenarDeMayorAMenor() {
    for (int i = 1; i < cantidad_; i++) {
        RegistroPuntuacion actual = registros_[i];
        int j = i - 1;
        while (j >= 0 && registros_[j].puntos < actual.puntos) {
            registros_[j + 1] = registros_[j];
            j--;
        }
        registros_[j + 1] = actual;
    }
}

int GestorPuntuaciones::obtenerCantidad() const {
    return cantidad_;
}

const RegistroPuntuacion& GestorPuntuaciones::obtener(int posicion) const {
    if (posicion < 0 || posicion >= cantidad_) {
        throw std::out_of_range("Registro inexistente");
    }
    return registros_[posicion];
}

int GestorPuntuaciones::obtenerPuntosDe(const std::string& alias) const {
    int posicion = buscar(alias);
    return posicion >= 0 ? registros_[posicion].puntos : 0;
}

int GestorPuntuaciones::buscar(const std::string& alias) const {
    for (int i = 0; i < cantidad_; i++) {
        if (registros_[i].alias == alias) {
            return i;
        }
    }
    return -1;
}

/**
 * @details Cuando @c cantidad_ alcanza @c capacidad_, reserva un arreglo del
 * doble de tamaño, copia los elementos existentes y libera el arreglo anterior.
 */
void GestorPuntuaciones::agregarRegistro(const RegistroPuntuacion& registro) {
    if (cantidad_ == capacidad_) {
        int nuevaCapacidad = (capacidad_ > 0) ? capacidad_ * 2 : 16;
        RegistroPuntuacion* nuevo = new RegistroPuntuacion[nuevaCapacidad];
        for (int i = 0; i < cantidad_; i++) {
            nuevo[i] = registros_[i];
        }
        delete[] registros_;
        registros_ = nuevo;
        capacidad_ = nuevaCapacidad;
    }
    registros_[cantidad_] = registro;
    cantidad_++;
}

std::string GestorPuntuaciones::obtenerFechaActual() {
    std::time_t ahora = std::time(nullptr);
    std::tm tiempoLocal{};
#if defined(_WIN32)
    if (localtime_s(&tiempoLocal, &ahora) != 0) {
        return "1970-01-01";
    }
#else
    if (std::localtime_r(&ahora, &tiempoLocal) == nullptr) {
        return "1970-01-01";
    }
#endif
    char texto[16];
    if (std::strftime(texto, sizeof(texto), "%Y-%m-%d", &tiempoLocal) == 0) {
        return "1970-01-01";
    }
    return std::string(texto);
}