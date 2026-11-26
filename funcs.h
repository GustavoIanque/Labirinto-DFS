#ifndef FUNCS_H
#define FUNCS_H

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <ctype.h>

#define li 15
#define co 15

#define CAMINHO 0
#define PAREDE  1
#define JOGADOR 2
#define SAIDA   3
#define CAMINHO_DFS 4

extern int labirinto[li][co];

void g_mapa(int passos);
int movimento(int *li_atual, int *co_atual, char tecla, int *passos);
void jogar();

#endif