# Puzzle 8 (A* + SFML)

Proyecto de C++ del juego del 8-puzzle con interfaz gráfica en SFML y resolución usando el algoritmo A* con distancia Manhattan.

## Qué hace el programa

- **Modo manual:**
  - **Nivel 1 (libre):** sin límite de movimientos ni de pistas, puntos x1.
  - **Nivel 2 (desafío):** con límite de movimientos según la solución óptima, máximo 3 pistas y puntos x2.
  - Genera tableros aleatorios que sí tienen solución, permite pedir pistas resaltando la ficha y guarda los puntos acumulados por alias.
- **Modo inteligente:**
  - Permite cambiar fichas del tablero inicial y del tablero meta (o poner un inicio aleatorio y la meta estándar).
  - Busca el camino con A*, muestra cuántos movimientos toma y cuántos estados exploró (o avisa si no tiene solución), y deja avanzar o retroceder paso a paso o en automático.
- **Sonido y puntuaciones:**
  - Los sonidos se generan en el código con SFML sin necesitar archivos `.wav`/`.ogg`.
  - Las puntuaciones se guardan en `puntuaciones.txt` en la raíz del proyecto.

## Organización de carpetas

- `src/Bloque1_Estructuras_y_nodos`: `Nodo`, `Monticulo`, `PilaNodos`, `TablaHash`, `GrafoEstados` y `RegistroNodos`.
- `src/Bloque2_Logica_del_Juego`: `Tablero`, `Heuristica`, `Solucion`, `Solucionador`, `SolucionadorAEstrella` y `ReglasJuego`.
- `src/Bloque3_Interfaz`: `mainInterfaz.cpp`, `Aplicacion`, `ComponentesUI`, `Pantallas`, `PantallaJuego` y `PantallaInteligente`.

## Cómo compilar y correr

Necesitas CMake, un compilador de C++ y SFML.
Desde la carpeta raíz del proyecto:

```bash
cmake -S . -B build
cmake --build build
./build/puzzle8

## Integrante
- Diego Leonardo Maldonado Ramírez
