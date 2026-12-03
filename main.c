#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "tipos.h"
#include "arquivos.h"
#include "times.h"
#include "jogadores.h"
#include "apostas.h"

// --- FUNÇÃO PRINCIPAL ---
int main() {
    srand(time(NULL));

    Time times[10];
    Jogador jogadores[100];
    Apostador user;

    int qtdTimes = 0;
    int qtdJogadores = 0;
    int opcao;

    // Carrega ou cria automaticamente os ficheiros ao iniciar
    carregarDados(times, &qtdTimes, jogadores, &qtdJogadores, &user);

    do {
        printf("\n=================================================\n");
        printf("   CAMPEONATO DE BASQUETE & CASINO VIRTUAL\n");
        printf("=================================================\n");
        printf(" Seu Saldo Atual: R$ %.2f\n", user.saldo);
        printf("-------------------------------------------------\n");
        printf(" 1. Cadastrar Time\n");
        printf(" 2. Financiar/Cadastrar Jogador (Custo: R$ 20.00)\n");
        printf(" 3. Listar Times e Classificações\n");
        printf(" 4. Listar Jogadores\n");
        printf(" 5. Editar Jogador\n");
        printf(" 6. Excluir Jogador\n");
        printf(" 7. Apostar em uma Partida (Simular Jogo)\n");
        printf(" 0. Salvar e Sair do Programa\n");
        printf("=================================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                cadastrarTime(times, &qtdTimes);
                break;
            case 2:
                cadastrarJogador(jogadores, &qtdJogadores, times, qtdTimes, &user);
                break;
            case 3:
                listarTimes(times, qtdTimes);
                break;
            case 4:
                listarJogadores(jogadores, qtdJogadores, times, qtdTimes);
                break;
            case 5:
                editarJogador(jogadores, qtdJogadores, times, qtdTimes);
                break;
            case 6:
                excluirJogador(jogadores, &qtdJogadores, times, qtdTimes);
                break;
            case 7:
                simularPartidaEApostar(times, qtdTimes, &user);
                break;
            case 0:
                salvarDados(times, qtdTimes, jogadores, qtdJogadores, user);
                printf("\nDados salvos nos arquivos com sucesso! Encerrando...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
        if (user.saldo <= 0) {
            printf("\nVOCÊ TÁ FALIDO E FOI EXPULSO DO CASSINO!\n");
            salvarDados(times, qtdTimes, jogadores, qtdJogadores, user);
            opcao = 0;
        }
    } while (opcao != 0);

    return 0;
}
