#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ui_inicio.h"
#include "palabras.h" 



void mostrar_reglas(){
    printf("\n¡Hola! Reglas basicas del juego son:\n");
    printf("- Tenes 6 errores permitidos como maximo.\n");
    printf("- Ingresa una letra por turno.\n");
    printf("- Letras repetidas o invalidas no restan intentos.\n");
}
void pedir_nombre_jugador(Ranking *jugador) {
    printf("Ingresa tu nombre: ");
    scanf(" %29[^\n]", jugador->nombre_jugador);
    getchar();
    jugador->puntaje_jugador = 0;
}


