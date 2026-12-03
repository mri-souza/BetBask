#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "tipos.h"

void carregarDados(Time times[], int *qtdTimes, Jogador jogadores[], int *qtdJogadores, Apostador *user);
void salvarDados(Time times[], int qtdTimes, Jogador jogadores[], int qtdJogadores, Apostador user);

#endif