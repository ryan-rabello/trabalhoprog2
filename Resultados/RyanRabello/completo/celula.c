#include <stdlib.h>
#include <stdio.h>
#include "celula.h"

struct Celula {
    void *acao;
    func_ptr_executa executa;
    func_ptr_imprime imprime;
    func_ptr_desaloca desaloca;
    Jogador *ocupante;
};

Celula *criaCelula(void *acao, func_ptr_executa executa, func_ptr_imprime imprime, func_ptr_desaloca desaloca){
    Celula *celula = malloc(sizeof(Celula));
    if (!celula) return NULL;

    celula->acao = acao;
    celula->executa = executa;
    celula->imprime = imprime;
    celula->desaloca = desaloca;
    celula->ocupante = NULL;

    return celula;
}

int executaAcaoCelula(Celula *c, Jogador *j){
    return c->executa(c->acao, j);
}

void *obtemAcaoCelula(Celula *c){
    return c->acao;
}

Jogador *obtemOcupanteCelula(Celula *c){
    return c->ocupante;
}

void defineOcupanteCelula(Celula *c, Jogador *j){
    c->ocupante = j;
}

int estaOcupadaCelula(Celula *c){
    return (c->ocupante != NULL);
}

void imprimeCelula(Celula *c, int posicao){
    printf("[%d] ", posicao);
    c->imprime(c->acao);

    if (estaOcupadaCelula(c)){
        printf(" <- %s", obtemNomeJogador(c->ocupante));
    }

    printf("\n");
}

void desalocaCelula(Celula *c){
    c->desaloca(c->acao);
    free(c);
}