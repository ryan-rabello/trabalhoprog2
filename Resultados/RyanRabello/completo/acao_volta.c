#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "acao_volta.h"
#include "celula.h"

struct Volta{
    int n;
};

Volta *criaVolta(int n){
    Volta *volta = malloc(sizeof(Volta));
    if (!volta) return NULL;

    volta->n = n;

    return volta;
}

Volta *leVolta(){
    int n;

    scanf(" %d", &n);

    return criaVolta(n);
}

int executaVolta(void *dado, Jogador *j){
    Volta *a = dado;

    return -a->n;
}

void imprimeVolta(void *dado){
    Volta *a = dado;

    printf("VOLTA %d", a->n);
}

void desalocaVolta(void *dado){
    Volta *a = dado;

    free(a);
}