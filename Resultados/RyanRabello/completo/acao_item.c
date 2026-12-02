#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "acao_item.h"
#include "celula.h"

#include "jogador.h"

struct Item{
    char nome[MAX_TAM_NOME_ITEM];
    int preco;
    int bonus;
};

Item *criaItem(char *nome, int preco, int bonus){
    Item *item = malloc(sizeof(Item));
    if (!item)
        return NULL;

    strcpy(item->nome, nome);
    item->preco = preco;
    item->bonus = bonus;

    return item;
}

Item *leItem(){
    char nome[MAX_TAM_NOME_ITEM];
    int preco, bonus;

    scanf(" %20s %d %d", nome, &preco, &bonus);

    return criaItem(nome, preco, bonus);
}

int executaItem(void *dado, Jogador *j){
    Item *a = dado;

    if (obtemOuroJogador(j) >= a->preco){
        adicionaForcaJogador(j, a->bonus);
        adicionaOuroJogador(j, -a->preco);
    }

    return 0;
}

void imprimeItem(void *dado){
    Item *a = dado;

    printf("ITEM %s (P:%d F:+%d)", a->nome, a->preco, a->bonus);
}

void desalocaItem(void *dado){
    Item *a = dado;

    free(a);
}
