#ifndef RANKING_H
#define RANKING_H

/*
* Estás constantes definen el tamaño
* nombre del jugador
* y el ranking que tiene
*/
#define NOMBRE_JUGADOR 30
#define TOTAL_RANKING 5

typedef struct 
{
    char nombre_jugador[NOMBRE_JUGADOR];
    int puntaje_jugador;
} Ranking;

int leer_ranking(Ranking *rank, const char *filename);
int agregar_nuevo_puntaje(Ranking *nuevo_registro);
int guardar_ranking(Ranking *rank, int leidos, const char *filename);
void mostrar_ranking();


#endif