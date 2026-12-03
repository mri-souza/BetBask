#include <stdio.h>
#include <string.h>
#include "jogadores.h"
#include "times.h"   // usa listarTimes()

void cadastrarJogador(Jogador jogadores[], int *qtdJogadores, Time times[], int qtdTimes, Apostador *user) {
    if (*qtdJogadores >= 100) {                            
       printf("\nLimite de jogadores atingido!\n");       
       return;                                            
    } 
    if (qtdTimes == 0) {
        printf("\nVoce precisa cadastrar pelo menos um time antes!\n");
        return;
    }

    if (user->saldo < 20.0) {
        printf("\nSaldo insuficiente! Voce precisa de R$ 20.00 para financiar/cadastrar um jogador.\n");
        return;
    }

    printf("\n--- FINANCIAR / CADASTRAR JOGADOR (Custo: R$ 20.00) ---\n");
    listarTimes(times, qtdTimes);

    int idTimeBusca;
    printf("\nDigite o ID do time para o qual deseja contratar o jogador: ");
    scanf("%d", &idTimeBusca);
    getchar();

    int timeExiste = 0;
    for (int i = 0; i < qtdTimes; i++) {
        if (times[i].id == idTimeBusca) {
            timeExiste = 1;
            break;
        }
    }

    if (!timeExiste) {
        printf("ID de time invalido!\n");
        return;
    }

    jogadores[*qtdJogadores].id = *qtdJogadores + 1;
    jogadores[*qtdJogadores].id_time = idTimeBusca;

    printf("Nome do Jogador: ");
    fgets(jogadores[*qtdJogadores].nome, 50, stdin);
    jogadores[*qtdJogadores].nome[strcspn(jogadores[*qtdJogadores].nome, "\n")] = 0;

    printf("Posicao (Armador, Ala, Pivo): ");
    fgets(jogadores[*qtdJogadores].posicao, 20, stdin);
    jogadores[*qtdJogadores].posicao[strcspn(jogadores[*qtdJogadores].posicao, "\n")] = 0;

    printf("Numero da Camisa: ");
    scanf("%d", &jogadores[*qtdJogadores].numero);
    getchar();

    user->saldo -= 20.0;

    printf("\nJogador %s contratado com sucesso! R$ 20.00 descontados do seu saldo.\n", jogadores[*qtdJogadores].nome);
    (*qtdJogadores)++;
}

void listarJogadores(Jogador jogadores[], int qtdJogadores, Time times[], int qtdTimes) {
    printf("\n=== ELENCO DE JOGADORES ===\n");
    if (qtdJogadores == 0) {
        printf("Nenhum jogador cadastrado.\n");
        return;
    }

    for (int i = 0; i < qtdJogadores; i++) {
        char nomeTime[50] = "Sem Time";
        for (int j = 0; j < qtdTimes; j++) {
            if (times[j].id == jogadores[i].id_time) {
                strcpy(nomeTime, times[j].nome);
                break;
            }
        }

        printf("ID: %d | Nome: %-18s | Camisa: %-2d | Posicao: %-8s | Time: %s\n", 
               jogadores[i].id, jogadores[i].nome, jogadores[i].numero, jogadores[i].posicao, nomeTime);
    }
}

void editarJogador(Jogador jogadores[], int qtdJogadores, Time times[], int qtdTimes) {
    if (qtdJogadores == 0) {
        printf("\nNenhum jogador disponivel para editar.\n");
        return;
    }

    listarJogadores(jogadores, qtdJogadores, times, qtdTimes);

    int idBusca;
    printf("\nDigite o ID do jogador que deseja editar: ");
    scanf("%d", &idBusca);
    getchar();

    int indice = -1;
    for (int i = 0; i < qtdJogadores; i++) {
        if (jogadores[i].id == idBusca) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        printf("Jogador nao encontrado!\n");
        return;
    }

    printf("\n--- Novo Nome do Jogador: ");
    fgets(jogadores[indice].nome, 50, stdin);
    jogadores[indice].nome[strcspn(jogadores[indice].nome, "\n")] = 0;

    printf("--- Nova Posicao: ");
    fgets(jogadores[indice].posicao, 20, stdin);
    jogadores[indice].posicao[strcspn(jogadores[indice].posicao, "\n")] = 0;

    printf("--- Novo Numero da Camisa: ");
    scanf("%d", &jogadores[indice].numero);
    getchar();

    printf("\nJogador atualizado com sucesso!\n");
}

void excluirJogador(Jogador jogadores[], int *qtdJogadores, Time times[], int qtdTimes) {
    if (*qtdJogadores == 0) {
        printf("\nNenhum jogador disponivel para excluir.\n");
        return;
    }

    listarJogadores(jogadores, *qtdJogadores, times, qtdTimes);

    int idBusca;
    printf("\nDigite o ID do jogador que deseja excluir: ");
    scanf("%d", &idBusca);
    getchar();

    int indice = -1;
    for (int i = 0; i < *qtdJogadores; i++) {
        if (jogadores[i].id == idBusca) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        printf("Jogador nao encontrado!\n");
        return;
    }

    for (int i = indice; i < *qtdJogadores - 1; i++) {
        jogadores[i] = jogadores[i + 1];
    }

    (*qtdJogadores)--;
    printf("\nJogador removido com sucesso!\n");
}