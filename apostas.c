#include <stdio.h>
#include <stdlib.h>
#include "apostas.h"
#include "times.h"   // usa listarTimes()

// --- SIMULAÇÃO DE APOSTAS ---

void simularPartidaEApostar(Time times[], int qtdTimes, Apostador *user) {
    if (qtdTimes < 2) {
        printf("\nE necessario ter pelo menos 2 times cadastrados para simular uma partida!\n");
        return;
    }

    if (user->saldo <= 0) {
        printf("\nVOCE ESTA FALIDO! Seu saldo e R$ 0.00.\n");
        return;
    }

    listarTimes(times, qtdTimes);

    int idTime1, idTime2;
    printf("\nDigite o ID do Time da Casa (Time 1): ");
    scanf("%d", &idTime1);
    printf("Digite o ID do Time Visitante (Time 2): ");
    scanf("%d", &idTime2);

    if (idTime1 == idTime2) {
        printf("Um time nao pode jogar contra ele mesmo!\n");
        return;
    }

    int idx1 = -1, idx2 = -1;
    for (int i = 0; i < qtdTimes; i++) {
        if (times[i].id == idTime1) idx1 = i;
        if (times[i].id == idTime2) idx2 = i;
    }

    if (idx1 == -1 || idx2 == -1) {
        printf("IDs de times invalidos!\n");
        return;
    }

    int idTimeApostado;
    float valorAposta;

    printf("\nEm qual time deseja apostar? (Digite %d para %s ou %d para %s): ", 
           times[idx1].id, times[idx1].nome, times[idx2].id, times[idx2].nome);
    scanf("%d", &idTimeApostado);

    if (idTimeApostado != times[idx1].id && idTimeApostado != times[idx2].id) {
        printf("Aposta invalida! Escolha um dos dois times do jogo.\n");
        return;
    }

    printf("Quanto deseja apostar? (Saldo atual: R$ %.2f): R$ ", user->saldo);
    scanf("%f", &valorAposta);

    if (valorAposta <= 0 || valorAposta > user->saldo) {
        printf("Valor de aposta invalido!\n");
        return;
    }

    // 1. Taxa de Mesa do Cassino (10%)
    float taxaMesa = valorAposta * 0.10;
    user->saldo -= taxaMesa;
    printf("\n[CASSINO] Taxa de mesa de 10%% (R$ %.2f) cobrada.\n", taxaMesa);

    printf("\n=== SIMULANDO A PARTIDA DE BASQUETE ===\n");
    int pts1 = 0, pts2 = 0;

    for (int quarto = 1; quarto <= 4; quarto++) {
        int ptsQuarto1 = (rand() % 15) + 15;
        int ptsQuarto2 = (rand() % 15) + 15;

        // Bônus para o time em que o jogador NÃO apostou (vantagem da casa)
        if (idTimeApostado == times[idx1].id) {
            ptsQuarto2 += (rand() % 6);
        } else {
            ptsQuarto1 += (rand() % 6);
        }

        pts1 += ptsQuarto1;
        pts2 += ptsQuarto2;

        printf("%d o Quarto: %s %d x %d %s\n", quarto, times[idx1].nome, ptsQuarto1, ptsQuarto2, times[idx2].nome);
    }

    if (pts1 == pts2) {
        printf("Prorrogacao!\n");
        if (idTimeApostado == times[idx1].id) pts2 += (rand() % 8) + 1;
        else pts1 += (rand() % 8) + 1;
    }

    printf("\n=========================================\n");
    printf(" PLACAR FINAL: %s %d x %d %s\n", times[idx1].nome, pts1, pts2, times[idx2].nome);
    printf("=========================================\n");

    int idVencedor = 0;
    if (pts1 > pts2) {
        times[idx1].vitorias++;
        times[idx2].derrotas++;
        idVencedor = times[idx1].id;
        printf("VITORIA DO %s!\n", times[idx1].nome);
    } else {
        times[idx2].vitorias++;
        times[idx1].derrotas++;
        idVencedor = times[idx2].id;
        printf("VITORIA DO %s!\n", times[idx2].nome);
    }

    // 2. Prêmio de vitória reduzido (40% de lucro)
    if (idTimeApostado == idVencedor) {
        float lucro = valorAposta * 1.50;
        user->saldo += lucro;
        printf("\nPARABENS! Voce acertou a aposta e ganhou R$ %.2f de lucro!\n", lucro);
    } else {
        user->saldo -= valorAposta;
        printf("\nVOCE PERDEU! A banca recolheu sua aposta de R$ %.2f.\n", valorAposta);
    }

    printf("Seu novo saldo e: R$ %.2f\n", user->saldo);
}