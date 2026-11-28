# Ahorcado en C - Trabajo Integrador Final

Este proyecto es un desarrollo en lenguaje C del clásico juego "El Ahorcado", realizado como Trabajo Integrador Final para la materia **Algorítmica y Programación I (2026)**.

## Integrantes y aportes

El equipo está conformado por 4 integrantes. Las responsabilidades se dividieron de manera equitativa entre los módulos del sistema:

* **Nacho Sanzone:** Arquitectura general, menú principal y bucle del programa (`main.c`) junto con la lógica central de la partida (`partida.h` / `ui_partida.c`: validación de letras, control de intentos y estado del juego). (Aprox. [X] horas).
* **Nicolás Ullua:** Pantalla de bienvenida, ingreso de jugador y reglas (`ui_inicio.h` / `ui_inicio.c`), además del diseño visual del tablero y la figura ASCII del ahorcado en consola. (Aprox. [X] horas).
* **Lautaro [Apellido]:** Gestión del banco de palabras y categorías (`palabras.h` / `ui_palabras.c`: lectura de archivos `.txt`, listado de categorías y selección aleatoria de palabras). (Aprox. [X] horas).
* **Alex [Apellido]:** Sistema de puntuación y persistencia en archivo binario (`ranking.h` / `ui_ranking.c` con `ranking.dat`), testing de casos límite (letras repetidas, entradas inválidas) y documentación. (Aprox. [X] horas).

## Reglas y controles del juego

**Objetivo:** Adivinar la palabra oculta dentro de la categoría elegida antes de cometer 6 errores (completar la figura del ahorcado).

### Reglas
1. Al iniciar, el programa solicita el nombre del jugador, muestra las reglas básicas y despliega el menú principal (**1. Jugar**, **2. Ver puntaje**, **3. Reglas**, **4. Salir**).
2. Al comenzar una partida, el jugador elige una de las tres categorías disponibles: **Animales**, **Deportes** o **Países**.
3. En cada turno, el jugador ingresa una sola letra (o `0` si desea abandonar la partida en curso).
4. Si la letra pertenece a la palabra oculta, se revelan todas sus posiciones.
5. Si la letra es incorrecta, se descuenta un intento y se dibuja una nueva parte de la figura del ahorcado.
6. Las letras repetidas o caracteres inválidos no descuentan intentos; el programa avisa al jugador para que vuelva a intentar.
7. **Fin de la partida:** El juego termina cuando se adivina la palabra completa o cuando los intentos restantes llegan a `0`. Al finalizar, se registra el puntaje en `ranking.dat` y se vuelve al menú principal.

### Controles
Se utiliza el teclado estándar. Se ingresa una letra (mayúscula o minúscula) o el número de opción del menú y se presiona `ENTER`.

## Compilación y ejecución

Asegúrate de tener los archivos de categorías (`animales.txt`, `deportes.txt`, `paises.txt`) en el mismo directorio que el ejecutable.

### Opción 1: Usando Make (recomendado)
El repositorio incluye un `Makefile` configurado con `-Wall`:

```bash
# Compilar el proyecto
make

# Ejecutar el juego
./ahorcado

# Limpiar archivos objeto (.o) y ejecutable
make clean