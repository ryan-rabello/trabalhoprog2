#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "acao_avanca.h"
#include "celula.h"

struct Avanca {
    int n;
};

Avanca *criaAvanca(int n){
    Avanca *avanca = malloc(sizeof(Avanca));
    if (!avanca)
        return NULL;

    avanca->n = n;

    return avanca;
}

Avanca *leAvanca(){
    int n;

    scanf(" %d", &n);

    return criaAvanca(n);
}

int executaAvanca(void *dado, Jogador *j){
    Avanca *a = dado;

    return a->n;
}

void imprimeAvanca(void *dado){
    Avanca *a = dado;

    printf("AVANCA %d", a->n);
}

void desalocaAvanca(void *dado){
    Avanca *a = dado;

    free(a);
}