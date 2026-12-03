#include <stdio.h>
#include "arquivos.h"

// --- FUNÇÕES DE ARQUIVOS (.TXT) ---

void carregarDados(Time times[], int *qtdTimes, Jogador jogadores[], int *qtdJogadores, Apostador *user) {
    FILE *fTimes = fopen("times.txt", "r");
    FILE *fJogadores = fopen("jogadores.txt", "r");
    FILE *fUser = fopen("apostador.txt", "r");

    *qtdTimes = 0;
    *qtdJogadores = 0;
    user->saldo = 100.0;

    // Se times.txt nao existir, cria com times padrao
    if (fTimes == NULL) {
        FILE *criaTimes = fopen("times.txt", "w");
        if (criaTimes != NULL) {
            fprintf(criaTimes, "1;Lakers;Los Angeles;0;0\n");
            fprintf(criaTimes, "2;Bulls;Chicago;0;0\n");
            fclose(criaTimes);
        }
        fTimes = fopen("times.txt", "r");
    }

    if (fTimes != NULL) {
        while (fscanf(fTimes, "%d;%49[^;];%29[^;];%d;%d\n", 
                      &times[*qtdTimes].id, 
                      times[*qtdTimes].nome, 
                      times[*qtdTimes].cidade, 
                      &times[*qtdTimes].vitorias, 
                      &times[*qtdTimes].derrotas) == 5) {
            (*qtdTimes)++;
        }
        fclose(fTimes);
    }

    // Se jogadores.txt nao existir, cria com elenco padrao
    if (fJogadores == NULL) {
        FILE *criaJog = fopen("jogadores.txt", "w");
        if (criaJog != NULL) {
            fprintf(criaJog, "1;LeBron James;Ala;23;1\n");
            fprintf(criaJog, "2;Anthony Davis;Pivo;3;1\n");
            fprintf(criaJog, "3;Michael Jordan;Armador;23;2\n");
            fclose(criaJog);
        }
        fJogadores = fopen("jogadores.txt", "r");
    }

    if (fJogadores != NULL) {
        while (fscanf(fJogadores, "%d;%49[^;];%19[^;];%d;%d\n", 
                      &jogadores[*qtdJogadores].id, 
                      jogadores[*qtdJogadores].nome, 
                      jogadores[*qtdJogadores].posicao, 
                      &jogadores[*qtdJogadores].numero, 
                      &jogadores[*qtdJogadores].id_time) == 5) {
            (*qtdJogadores)++;
        }
        fclose(fJogadores);
    }

    // Se apostador.txt nao existir, define saldo inicial
    if (fUser == NULL) {
        FILE *criaUser = fopen("apostador.txt", "w");
        if (criaUser != NULL) {
            fprintf(criaUser, "100.00\n");
            fclose(criaUser);
        }
        fUser = fopen("apostador.txt", "r");
    }

    if (fUser != NULL) {
        fscanf(fUser, "%f", &user->saldo);
        fclose(fUser);
    }
}

void salvarDados(Time times[], int qtdTimes, Jogador jogadores[], int qtdJogadores, Apostador user) {
    FILE *fTimes = fopen("times.txt", "w");
    FILE *fJogadores = fopen("jogadores.txt", "w");
    FILE *fUser = fopen("apostador.txt", "w");

    if (fTimes != NULL) {
        for (int i = 0; i < qtdTimes; i++) {
            fprintf(fTimes, "%d;%s;%s;%d;%d\n", 
                    times[i].id, times[i].nome, times[i].cidade, times[i].vitorias, times[i].derrotas);
        }
        fclose(fTimes);
    }

    if (fJogadores != NULL) {
        for (int i = 0; i < qtdJogadores; i++) {
            fprintf(fJogadores, "%d;%s;%s;%d;%d\n", 
                    jogadores[i].id, jogadores[i].nome, jogadores[i].posicao, jogadores[i].numero, jogadores[i].id_time);
        }
        fclose(fJogadores);
    }

    if (fUser != NULL) {
        fprintf(fUser, "%.2f\n", user.saldo);
        fclose(fUser);
    }
}