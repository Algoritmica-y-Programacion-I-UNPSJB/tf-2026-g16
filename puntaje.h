#ifndef PUNTAJE_H
#define PUNTAJE_H

#include <stdbool.h>
int calcular_puntaje(bool gano, int errores, int largo_palabra);
void mostrar_resumen(int largo_palabra, bool gano, int errores);

#endif