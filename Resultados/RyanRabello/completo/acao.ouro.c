#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "acao_ouro.h"
#include "celula.h"

struct Ouro{
    int qtde;
};

Ouro *criaOuro(int qtde){
    Ouro *ouro = malloc(sizeof(Ouro));
    if (!ouro) return NULL;

    ouro->qtde = qtde;

    return ouro;
}

Ouro *leOuro(){
    int qtde;

    scanf(" %d", &qtde);

    return criaOuro(qtde);
}

int executaOuro(void *dado, Jogador *j){
    Ouro *a = dado;

    adicionaOuroJogador(j, a->qtde);
    return 0;
}

void imprimeOuro(void *dado){
    Ouro *a = dado;

    printf("OURO %d", a->qtde);
}

void desalocaOuro(void *dado){
    Ouro *a = dado;

    free(a);
}