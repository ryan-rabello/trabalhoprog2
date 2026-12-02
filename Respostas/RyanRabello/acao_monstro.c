#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "acao_monstro.h"
#include "celula.h"

struct Monstro {
    char nome[MAX_TAM_NOME_MONSTRO];
    int forca; 
    int xp;
};

Monstro *criaMonstro(char *nome, int forca, int xp){
    Monstro *monstro = malloc(sizeof(Monstro));
    if (!monstro) return NULL;

    strcpy(monstro->nome, nome);
    monstro->forca = forca;
    monstro->xp = xp;

    return monstro;
}

Monstro *leMonstro(){
    char nome[MAX_TAM_NOME_MONSTRO];
    int forca, xp;

    scanf(" %20s %d %d", nome, &forca, &xp);

    return criaMonstro(nome, forca, xp);
}

int executaMonstro(void *dado, Jogador *j){
    Monstro *a = dado; 

    if (obtemForcaJogador(j) >= a->forca){
        adicionaXPJogador(j, a->xp);
        incrementaMonstrosDerrotadosJogador(j);
        return 0;
    } else {
        return RECUO_CELULA;
    }
}

void imprimeMonstro(void *dado){
    Monstro *a = dado;

    printf("MONSTRO %s (F:%d XP:%d)", a->nome, a->forca, a->xp);
}

void desalocaMonstro(void *dado){
    Monstro *a = dado;

    free(a);
}
