#ifndef JOGADORES_H
#define JOGADORES_H

#include "tipos.h"

void cadastrarJogador(Jogador jogadores[], int *qtdJogadores, Time times[], int qtdTimes, Apostador *user);
void listarJogadores(Jogador jogadores[], int qtdJogadores, Time times[], int qtdTimes);
void editarJogador(Jogador jogadores[], int qtdJogadores, Time times[], int qtdTimes);
void excluirJogador(Jogador jogadores[], int *qtdJogadores, Time times[], int qtdTimes);

#endif