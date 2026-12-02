#include <stdlib.h>
#include "mapa.h"

struct Mapa {
    Celula **celulas;
    int qtdeCelulas;
};

Mapa *criaMapa(){
    Mapa *mapa = malloc(sizeof(Mapa));
    if (!mapa) return NULL;

    mapa->celulas = NULL;
    mapa->qtdeCelulas = 0;

    return mapa;
}

void insereCelulaMapa(Mapa *m, void *acao, func_ptr_executa executa, func_ptr_imprime imprime, func_ptr_desaloca desaloca){
    Celula *celula = criaCelula(acao, executa, imprime, desaloca);
    if (!celula) return;

    Celula **tmp = realloc(m->celulas, (m->qtdeCelulas + 1) * sizeof(Celula *));
    if (!tmp){
        desalocaCelula(celula);
        return;
    }

    m->celulas = tmp;
    m->celulas[m->qtdeCelulas] = celula;
    m->qtdeCelulas++;
}

int obtemQtdCelulasMapa(Mapa *m){
    return m->qtdeCelulas;
}

int obtemPosicaoFimMapa(Mapa *m){
    return m->qtdeCelulas + 1;
}

Celula *obtemCelulaMapa(Mapa *m, int posicao){
    if (posicao <= 0 || posicao > m->qtdeCelulas){
        return NULL;
    }

    return m->celulas[posicao - 1];
}

Jogador *obtemOcupanteMapa(Mapa *m, int posicao){
    Celula *celula = obtemCelulaMapa(m, posicao);
    if (!celula) return NULL;
    Jogador *jogador = obtemOcupanteCelula(celula);

    return jogador;
}

void retiraJogadorMapa(Mapa *m, Jogador *j){
    int posicao = obtemPosicaoJogador(j);

    Celula *celula = obtemCelulaMapa(m, posicao);
    if (!celula) return;

    if (obtemOcupanteCelula(celula) == j){
        defineOcupanteCelula(celula, NULL);
    }
}

void moveJogadorMapa(Mapa *m, Jogador *j, int posicao){
    retiraJogadorMapa(m, j);

    definePosicaoJogador(j, posicao);

    Celula *celula = obtemCelulaMapa(m, posicao);
    if (!celula) return;

    defineOcupanteCelula(celula, j);
}

void recuaJogadorMapa(Mapa *m, Jogador *j, int origem){
    retiraJogadorMapa(m, j);
    int i = origem - 1;

    while (i > 0 && obtemOcupanteMapa(m, i) != NULL){
        i--;
    }

    moveJogadorMapa(m, j, i);
}

void imprimeCelulasMapa(Mapa *m){
    for(int i=0; i<m->qtdeCelulas; i++){
        imprimeCelula(m->celulas[i], i + 1);
    }
}

void desalocaMapa(Mapa *m){
    for (int i = 0; i < m->qtdeCelulas; i++){
        desalocaCelula(m->celulas[i]);
    }

    free(m->celulas);

    free(m);
}