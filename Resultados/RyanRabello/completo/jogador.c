#include "jogador.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

struct Jogador {
    char nome[MAX_TAM_NOME_JOGADOR];
    char cor[MAX_TAM_COR_JOGADOR];
    int forca, posicao, xp, ouro, qtdJogadas, vencidas, monstrosDerrotados;
};

Jogador *criaJogador(char *nome, char *cor, int forca){
    Jogador *novoJogador = malloc(sizeof(Jogador));
    if (!novoJogador) return NULL;

    strcpy(novoJogador->nome, nome);
    strcpy(novoJogador->cor, cor);
    novoJogador->forca = forca;
    novoJogador->posicao = 0;
    novoJogador->xp = 0;
    novoJogador->ouro = 0;
    novoJogador->qtdJogadas = 0;
    novoJogador->vencidas = 0;
    novoJogador->monstrosDerrotados = 0;

    return novoJogador;
}

Jogador *leJogador(){
    char nome[MAX_TAM_NOME_JOGADOR], cor[MAX_TAM_COR_JOGADOR];
    int forca;

    scanf(" %50[^\n]%*c", nome);
    scanf(" %15[^\n]%*c", cor);
    scanf(" %d%*c", &forca);

    return criaJogador(nome, cor, forca);
}

void *copiaJogador(void *d){
    Jogador *o = d;
    Jogador *copia = malloc(sizeof(Jogador));
    if (!copia) return NULL;

    strcpy(copia->nome, o->nome);
    strcpy(copia->cor, o->cor);
    copia->forca = o->forca;
    copia->xp = o->xp;
    copia->posicao = o->posicao;
    copia->ouro = o->ouro;
    copia->qtdJogadas = o->qtdJogadas;
    copia->vencidas = o->vencidas;
    copia->monstrosDerrotados = o->monstrosDerrotados;

    return copia;
}

int comparaNomeJogador(void *dado, void *nome){
    Jogador *j = dado;
    char *n = nome;

    return strcmp(j->nome, n) == 0;
}

int comparaOrdJogador(const void *d1, const void *d2){
    Jogador *a = *(Jogador **)d1;
    Jogador *b = *(Jogador **)d2;

    if (a->posicao != b->posicao){
        return b->posicao - a->posicao; 
    }

    if (a->forca != b->forca){
        return b->forca - a->forca;
    }

    if (a->xp != b->xp){
        return b->xp - a->xp;
    }

    return strcmp(a->nome, b->nome); /* A antes de Z */
}

int venceDisputaJogador(Jogador *desafiante, Jogador *ocupante){
    if (desafiante->forca > ocupante->forca){
        return 1;
    } else if (desafiante->forca == ocupante->forca){
        if (desafiante->xp > ocupante->xp){
            return 1;
        } else if (desafiante->xp == ocupante->xp){
            return 0;
        }
    }

    return 0;
}

char *obtemNomeJogador(Jogador *j){
    return j->nome;
}

int obtemPosicaoJogador(Jogador *j){
    return j->posicao;
}

int obtemForcaJogador(Jogador *j){
    return j->forca;
}

int obtemXPJogador(Jogador *j){
    return j->xp;
}

int obtemOuroJogador(Jogador *j){
    return j->ouro;
}

int obtemJogadasJogador(Jogador *j){
    return j->qtdJogadas;
}

int obtemDisputasVencidasJogador(Jogador *j){
    return j->vencidas;
}

int obtemMonstrosDerrotadosJogador(Jogador *j){
    return j->monstrosDerrotados;
}

void definePosicaoJogador(Jogador *j, int posicao){
    j->posicao = posicao;
}

void adicionaForcaJogador(Jogador *j, int forca){
    j->forca += forca;
}

void adicionaXPJogador(Jogador *j, int xp){
    j->xp += xp;
}

void adicionaOuroJogador(Jogador *j, int ouro){
    j->ouro += ouro;
}

void incrementaJogadasJogador(Jogador *j){
    j->qtdJogadas++;
}

void incrementaDisputasVencidasJogador(Jogador *j){
    j->vencidas++;
}

void incrementaMonstrosDerrotadosJogador(Jogador *j){
    j->monstrosDerrotados++;
}

void printEstadoJogador(void *dado){
    Jogador *j = dado;

    printf("- %s: casa %d | forca %d | xp %d | ouro %d\n", j->nome, j->posicao, j->forca, j->xp, j->ouro);
}

void printRankingJogador(Jogador *j, int colocacao){
    printf("%d. %s (%s) | casa %d | forca %d | xp %d\n", colocacao, j->nome, j->cor, j->posicao, j->forca, j->xp);
}

void printRelatorioJogador(void *dado){
    Jogador *j = dado;

    printf("- %s: jogadas %d | disputas vencidas %d | forca %d | xp %d | ouro %d\n", j->nome, j->qtdJogadas, j->vencidas, j->forca, j->xp, j->ouro);
}

void desalocaJogador(void *dado){
    Jogador *j = dado;

    free(j);
}
