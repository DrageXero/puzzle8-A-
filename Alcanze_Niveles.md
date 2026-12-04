# Alcance y reglas de operación de los niveles — Puzzle 8

## 1. Propósito
Este documento define el modo de operación y las reglas del juego implementadas en cada nivel del proyecto **Puzzle 8** (desarrollado en C++ con interfaz en SFML y búsqueda mediante el algoritmo A* con distancia Manhattan).

## 2. Condiciones generales del juego
- **Mecánica del tablero:** se trabaja sobre una cuadrícula de 3x3 con fichas numeradas del 1 al 8 y un espacio vacío. El jugador mueve una ficha adyacente al espacio libre (arriba, abajo, izquierda o derecha) hacia dicha casilla.
- **Generación y resolubilidad:** los tableros aleatorios del modo manual se generan verificando que tengan solución, evitando estados inalcanzables.
- **Puntuación:** se registra por alias del jugador acumulando puntos y permitiendo consultar el reporte ordenado de mayor a menor puntuación.

## 3. Modo manual — Nivel 1 (Libre)
Enfocado en jugar o practicar sin presión de límites ni restricciones:
- **Tablero inicial y meta:** inicia con una distribución aleatoria resoluble hacia el tablero objetivo.
- **Límite de movimientos:** sin límite de movimientos; el jugador puede realizar tantos desplazamientos como necesite para ordenar el tablero.
- **Pistas:** sin límite de pistas; al solicitar ayuda, el algoritmo A* evalúa estados y resalta la jugada sugerida.
- **Puntuación:** multiplicador de puntos `x1`, sumando los puntos obtenidos al alias del jugador en el registro de puntuaciones.

## 4. Modo manual — Nivel 2 (Desafío)
Enfocado en mayor dificultad mediante control de movimientos, límite de pistas y mayor recompensa:
- **Tablero inicial y meta:** inicia con una distribución aleatoria resoluble hacia el tablero objetivo.
- **Límite de movimientos:** cuenta con un límite máximo de movimientos calculado a partir de la solución óptima. Si se agotan los movimientos antes de resolver el tablero, la partida termina sin sumar puntos de victoria.
- **Pistas:** máximo de 3 pistas por partida; cada pista sugiere un movimiento válido mediante A* hasta agotar las disponibles.
- **Puntuación:** multiplicador de puntos `x2` al completar el reto dentro del límite de movimientos, acumulando el puntaje al alias del jugador.

## 5. Modo inteligente 
- Permite configurar el tablero inicial y el tablero objetivo (o utilizar inicio aleatorio con meta estándar).
- Verifica si existe solución y calcula la ruta óptima con A* (f(n) = g(n) + h(n) con distancia Manhattan), mostrando cantidad de movimientos y estados explorados, con opción de recorrer el camino paso a paso o en automático.