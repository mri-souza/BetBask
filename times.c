#include <stdio.h>
#include <string.h>
#include "times.h"

void cadastrarTime(Time times[], int *qtdTimes) {
    if (*qtdTimes >= 10) {                              
    printf("\nLimite de times atingido!\n");        
    return;                                         
    }
    printf("\n--- CADASTRO DE TIME ---\n");
    times[*qtdTimes].id = *qtdTimes + 1;

    printf("Nome do Time: ");
    fgets(times[*qtdTimes].nome, 50, stdin);
    times[*qtdTimes].nome[strcspn(times[*qtdTimes].nome, "\n")] = 0;

    printf("Cidade: ");
    fgets(times[*qtdTimes].cidade, 30, stdin);
    times[*qtdTimes].cidade[strcspn(times[*qtdTimes].cidade, "\n")] = 0;

    times[*qtdTimes].vitorias = 0;
    times[*qtdTimes].derrotas = 0;

    printf("Time '%s' cadastrado com sucesso com ID %d!\n", times[*qtdTimes].nome, times[*qtdTimes].id);
    (*qtdTimes)++;
}

void listarTimes(Time times[], int qtdTimes) {
    printf("\n=== TABELA DE CLASSIFICACAO DOS TIMES ===\n");
    if (qtdTimes == 0) {
        printf("Nenhum time cadastrado.\n");
        return;
    }

    printf("ID | %-20s | %-15s | Vitorias | Derrotas\n", "Nome", "Cidade");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < qtdTimes; i++) {
        printf("%-2d | %-20s | %-15s | %-8d | %-8d\n", 
               times[i].id, times[i].nome, times[i].cidade, times[i].vitorias, times[i].derrotas);
    }
}