/**
 * @file ReglasJuego.h
 * @brief Definición de niveles de dificultad, generador de tableros y gestor de puntuaciones.
 */

#ifndef REGLASJUEGO_H
#define REGLASJUEGO_H

#include <string>

#include "Tablero.h"

/**
 * @brief Clase base abstracta para los niveles de dificultad del modo manual.
 *
 * Define las reglas de cada nivel (límite de movimientos, cantidad máxima de
 * pistas y multiplicador de puntaje) y calcula la puntuación obtenida al ganar.
 */
class Nivel {
public:
    /**
     * @brief Destructor virtual por defecto para borrar niveles desde la base.
     */
    virtual ~Nivel() = default;

    /**
     * @brief Devuelve el nombre visible del nivel.
     * @return Nombre del nivel.
     */
    virtual std::string obtenerNombre() const = 0;

    /**
     * @brief Devuelve una descripción breve de las reglas del nivel.
     * @return Descripción del nivel.
     */
    virtual std::string obtenerDescripcion() const = 0;

    /**
     * @brief Calcula el límite máximo de movimientos para una partida.
     * @param movimientosOptimos Cantidad de movimientos de la solución más corta.
     * @return Límite permitido de movimientos, o @c -1 si no existe límite.
     */
    virtual int calcularLimiteMovimientos(int movimientosOptimos) const = 0;

    /**
     * @brief Devuelve el máximo de pistas permitidas en el nivel.
     * @return Cantidad máxima de pistas, o @c -1 si son ilimitadas.
     */
    virtual int obtenerMaximoPistas() const = 0;

    /**
     * @brief Devuelve el multiplicador de puntos aplicado en este nivel.
     * @return Factor multiplicador de puntaje.
     */
    virtual int obtenerMultiplicador() const = 0;

    /**
     * @brief Calcula los puntos ganados al completar una partida.
     * @param movimientos Cantidad de movimientos realizados (@c movimientos >= 0).
     * @param pistas Cantidad de pistas utilizadas (@c pistas >= 0).
     * @return Puntaje final multiplicado por @c obtenerMultiplicador().
     * @throws std::invalid_argument Si @p movimientos o @p pistas son negativos.
     */
    int calcularPuntaje(int movimientos, int pistas) const;
};

/**
 * @brief Nivel 1: sin límite de movimientos, pistas ilimitadas y multiplicador @c 1.
 */
class NivelLibre : public Nivel {
public:
    std::string obtenerNombre() const override;
    std::string obtenerDescripcion() const override;
    int calcularLimiteMovimientos(int movimientosOptimos) const override;
    int obtenerMaximoPistas() const override;
    int obtenerMultiplicador() const override;
};

/**
 * @brief Nivel 2: límite de movimientos, máximo de 3 pistas y multiplicador @c 2.
 */
class NivelDesafio : public Nivel {
public:
    std::string obtenerNombre() const override;
    std::string obtenerDescripcion() const override;
    int calcularLimiteMovimientos(int movimientosOptimos) const override;
    int obtenerMaximoPistas() const override;
    int obtenerMultiplicador() const override;
};

/**
 * @brief Genera configuraciones iniciales aleatorias con solución garantizada.
 */
class GeneradorTableros {
public:
    /**
     * @brief Crea un tablero aleatorio resoluble a partir de @p meta.
     * @param meta Tablero objetivo desde el cual se aplican movimientos legales.
     * @param pasos Cantidad de movimientos aleatorios por iteración (mayor que @c 0).
     * @return Tablero distinto de @p meta con la misma paridad de inversiones.
     * @throws std::invalid_argument Si @p pasos es menor o igual a @c 0.
     */
    static Tablero crearAleatorio(const Tablero& meta, int pasos = 80);
};

/**
 * @brief Registro de puntuación acumulado de un jugador.
 */
struct RegistroPuntuacion {
    std::string alias; ///< Identificador del jugador.
    int puntos = 0;    ///< Puntaje acumulado.
    std::string fecha; ///< Fecha de la última partida en formato @c AAAA-MM-DD.
};

/**
 * @brief Administra, ordena y persiste en disco las puntuaciones de los jugadores.
 *
 * Almacena los registros en un arreglo dinámico redimensionable y los guarda en
 * un archivo de texto con formato @c alias;puntos;fecha.
 */
class GestorPuntuaciones {
public:
    /**
     * @brief Construye el gestor y carga los registros existentes si el archivo existe.
     * @param archivo Ruta o nombre del archivo de puntuaciones.
     * @throws std::invalid_argument Si @p archivo está vacío.
     */
    explicit GestorPuntuaciones(const std::string& archivo = "puntuaciones.txt");

    /**
     * @brief Libera el arreglo dinámico de registros.
     */
    ~GestorPuntuaciones();

    GestorPuntuaciones(const GestorPuntuaciones&) = delete;
    GestorPuntuaciones& operator=(const GestorPuntuaciones&) = delete;

    /**
     * @brief Lee el archivo de puntuaciones y reemplaza los registros en memoria.
     * @return @c true si el archivo se abrió correctamente, @c false en caso contrario.
     */
    bool cargar();

    /**
     * @brief Escribe todos los registros actuales en el archivo configurado.
     * @return @c true si se guardó correctamente, @c false si no pudo abrirse el archivo.
     */
    bool guardar() const;

    /**
     * @brief Acumula @p puntos a @p alias (creándolo si no existe) y guarda en disco.
     * @param alias Nombre del jugador (no vacío y sin @c ';').
     * @param puntos Puntos a sumar (@c puntos >= 0).
     * @throws std::invalid_argument Si @p alias está vacío, contiene @c ';' o @p puntos es negativo.
     */
    void acumularPuntos(const std::string& alias, int puntos);

    /**
     * @brief Ordena los registros en memoria de mayor a menor puntaje.
     */
    void ordenarDeMayorAMenor();

    /**
     * @brief Devuelve la cantidad de jugadores registrados.
     * @return Número de registros almacenados.
     */
    int obtenerCantidad() const;

    /**
     * @brief Devuelve el registro ubicado en @p posicion.
     * @param posicion Índice del registro en el rango @c [0, obtenerCantidad() - 1].
     * @return Referencia constante al @c RegistroPuntuacion solicitado.
     * @throws std::out_of_range Si @p posicion está fuera del rango válido.
     */
    const RegistroPuntuacion& obtener(int posicion) const;

    /**
     * @brief Devuelve los puntos acumulados de @p alias, o @c 0 si no existe.
     * @param alias Nombre del jugador a consultar.
     * @return Puntaje acumulado del jugador.
     */
    int obtenerPuntosDe(const std::string& alias) const;

private:
    RegistroPuntuacion* registros_; ///< Arreglo dinámico de registros.
    int cantidad_;                  ///< Cantidad actual de registros en uso.
    int capacidad_;                 ///< Capacidad reservada del arreglo dinámico.
    std::string archivo_;           ///< Ruta del archivo de persistencia.

    /**
     * @brief Busca el índice de @p alias en @c registros_.
     * @param alias Nombre del jugador a buscar.
     * @return Índice de @p alias, o @c -1 si no está registrado.
     */
    int buscar(const std::string& alias) const;

    /**
     * @brief Añade @p registro al arreglo, duplicando capacidad si está lleno.
     * @param registro Registro a agregar.
     */
    void agregarRegistro(const RegistroPuntuacion& registro);

    /**
     * @brief Obtiene la fecha local actual formateada como @c AAAA-MM-DD.
     * @return Cadena con la fecha actual.
     */
    static std::string obtenerFechaActual();
};

#endif