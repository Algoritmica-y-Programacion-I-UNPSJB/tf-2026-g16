#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "ranking.h"
/*
* Estás constantes definen el tamaño
* nombre del jugador
* y el ranking que tiene
*/
#define NOMBRE_JUGADOR 30
#define TOTAL_RANKING 5

/**
 * @brief la función leerá el archivo del ranking, y devolverá el total de las personas dentro del ranking.
 *  Se busca llenar un arreglo tipo struct con la cantidad de personas que entran al ranking.
 * @return la cantidad de personas leídas y con ese resultado trabajan otras funciones.
 */ 

int leer_ranking(Ranking *rank, const char *filename)
{
    FILE *file = fopen(filename, "rb");
    if (file == NULL)
    {
        perror("¡El archivo no existe");
        return -1;
    }

    size_t leidos = fread(rank, sizeof(Ranking), TOTAL_RANKING, file);
    fclose(file);

    return leidos;
}

/**
* @brief la función guardará el registro luego de ser comparado por otra función en el archivo ranking.dat
* @param rank Arreglo evaluado, comparado y ordenado.
* @param filename Documento donde se guardará
* @return En este caso devolveré la cantidad de escritos y leidos del archivo:
     si lee 0, escribe 0, si lee 1, escribe 1,etc.
*/
int guardar_ranking(Ranking *rank, int leidos, const char *filename)
{
    FILE *guardado = fopen(filename, "wb");
    if(guardado == NULL)
    {
        perror("¡Error al abrir el archivo!");
        return 0;
    }

    size_t escritos = fwrite(rank, sizeof(Ranking), leidos, guardado);

    fclose(guardado);

    return escritos == leidos;
}

/**
 * @brief Compara el puntaje de un nuevo jugador con los registros
 *        existentes y lo incorpora al ranking si corresponde.
 *
 * El ranking se mantiene ordenado de mayor a menor puntaje.
 * Si hay espacio disponible, se incrementa la cantidad de registros.
 * Si está lleno, se descarta el último jugador al insertar uno nuevo.
 *
 * @param nuevo_registro Estructura con el nombre y puntaje del jugador.
 * @return 1 si el registro se guardó correctamente, 0 en caso contrario.
 */
int agregar_nuevo_puntaje(Ranking *nuevo_registro)
{
    Ranking rank[TOTAL_RANKING];
    bool agregado = false;

    int leidos = leer_ranking(rank, "ranking.dat");

    if (leidos == -1)
    {
        leidos = 0;
    }

    /*
     * Determina la última posición que puede ocuparse.
     * Si el ranking tiene espacio, utiliza la siguiente posición libre.
     * Si está lleno, utiliza la última posición del arreglo.
     */
    int ultimo_indice = leidos < TOTAL_RANKING
                        ? leidos
                        : TOTAL_RANKING - 1;

    /*
     * Busca la posición correspondiente al nuevo puntaje.
     * Al encontrarla, desplaza los registros hacia la derecha
     * para conservar el orden de mayor a menor puntaje.
     */
    for (int i = 0; i < leidos && !agregado; i++)
    {
        if (nuevo_registro->puntaje_jugador > rank[i].puntaje_jugador)
        {
            for (int j = ultimo_indice; j > i; j--)
            {
                rank[j] = rank[j - 1];
            }

            rank[i] = *nuevo_registro;

            /*
             * Si todavía hay espacio, se actualiza la cantidad
             * de registros válidos del ranking.
             */
            if (leidos < TOTAL_RANKING)
            {
                leidos++;
            }

            agregado = true;
        }
    }

    /*
     * Si no superó ningún puntaje existente y hay espacio disponible,
     * agrega el nuevo jugador al final del ranking.
     */
    if (!agregado && leidos < TOTAL_RANKING)
    {
        rank[leidos] = *nuevo_registro;
        leidos++;
        agregado = true;
    }

    /*
     * Guarda el ranking actualizado únicamente si se incorporó
     * el nuevo registro.
     */
    if (agregado)
    {
        return guardar_ranking(rank, leidos, "ranking.dat");
    }

    return 0;
}

/**
 * @brief Muestra las 5 posiciones del ranking, indicando
 * los jugadores registrados y las posiciones vacías, si las hay.
 * Se usa un if de guarda, si falla la lectura del archivo, se informa el error
 * y se finaliza la función. 
 */

void mostrar_ranking() 
{
    Ranking rank[TOTAL_RANKING];

    int leidos = leer_ranking(rank, "ranking.dat");
    if (leidos == -1)
    {
        printf("No se pudo leer el ranking.\n");
        return;
    }

    for(int i = 0; i < TOTAL_RANKING; i++)
    {
        if (i < leidos)
        {
            printf("%d. %20s | %d\n", i + 1, rank[i].nombre_jugador, rank[i].puntaje_jugador);
        }
        else
        {
            printf("%d. vacío\n", i + 1);
        }
    }

    return;
}