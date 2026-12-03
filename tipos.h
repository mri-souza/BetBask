#ifndef TIPOS_H
#define TIPOS_H

typedef struct {
    int id;
    char nome[50];
    char cidade[30];
    int vitorias;
    int derrotas;
} Time;

typedef struct {
    int id;
    char nome[50];
    char posicao[20];
    int numero;
    int id_time;
} Jogador;

typedef struct {
    float saldo;
} Apostador;

#endif