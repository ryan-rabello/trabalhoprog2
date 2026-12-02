#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "mapa.h"
#include "jogador.h"
#include "jogo.h"
#include "acao_avanca.h"
#include "acao_item.h"
#include "acao_monstro.h"
#include "acao_ouro.h"
#include "acao_vazia.h"
#include "acao_volta.h"
#include "dado.h"

struct Jogo {
    Mapa *mapa;
    Jogador **jogadores;
    int qtdeJogadores;
    int proximo;
    Jogador *vencedor;
    int totalJogadas, totalDisputas;
};

Jogo *criaJogo(){
    Jogo *jogo = malloc(sizeof(Jogo));
    if (!jogo) return NULL;

    Mapa *mapa = criaMapa();
    if (!mapa){
        free(jogo);
        return NULL;
    } 
    
    jogo->mapa = mapa;

    jogo->jogadores = NULL;
    jogo->qtdeJogadores = 0;
    jogo->proximo = 0;
    jogo->vencedor = NULL;
    jogo->totalDisputas = 0;
    jogo->totalJogadas = 0;

    return jogo;
}

void desalocaJogo(Jogo *j){
    if (!j) return;

    for(int i=0; i<j->qtdeJogadores; i++){
        desalocaJogador(j->jogadores[i]);
    }

    free(j->jogadores);

    desalocaMapa(j->mapa);

    free(j);
}

void cadastraJogadorJogo(Jogo *j){
    Jogador *jogador = leJogador();
    if (!jogador){
        desalocaJogador(jogador);
        return;
    }

    for(int i=0; i<j->qtdeJogadores; i++){
        if (comparaNomeJogador(j->jogadores[i], obtemNomeJogador(jogador))){
            desalocaJogador(jogador);
            return;
        }
    }

    Jogador **tmp = realloc(j->jogadores, (j->qtdeJogadores + 1) * sizeof(Jogador *));
    if (!tmp){
        desalocaJogador(jogador);
        return;
    }

    j->jogadores = tmp;
    j->jogadores[j->qtdeJogadores] = jogador;
    j->qtdeJogadores++;
}

void imprimeEstadoJogo(Jogo *j){
    printf("=========== ESTADO ============\n");

    int primeiro = 1;
    printf("[INICIO]");
    for (int i=0; i<j->qtdeJogadores; i++){
        if (obtemPosicaoJogador(j->jogadores[i]) == 0){
            if (primeiro)
                printf(" <- ");
            else
                printf(", ");
            printf("%s", obtemNomeJogador(j->jogadores[i]));
            primeiro = 0;
        }
    }
    printf("\n");

    imprimeCelulasMapa(j->mapa);

    printf("[FIM]");
    if (j->vencedor){
        printf(" <- %s", obtemNomeJogador(j->vencedor));
    }
    printf("\n");

    printf("-------------------------------\n");

    for(int i=0; i<j->qtdeJogadores; i++){
        printEstadoJogador(j->jogadores[i]);
    }

    if(j->vencedor == NULL){
        printf("- Situacao: EM ANDAMENTO\n");
    } else {
        printf("- Situacao: VENCEDOR %s\n", obtemNomeJogador(j->vencedor));
    }

    printf("===============================\n");
}

void imprimeRelatorioJogo(Jogo *j){
    printf("========= RELATORIO ===========\n");
    printf("- Celulas do mapa: %d\n", obtemQtdCelulasMapa(j->mapa));
    printf("- Jogadores: %d\n", j->qtdeJogadores);
    printf("- Jogadas totais: %d\n", j->totalJogadas);
    printf("- Disputas: %d\n", j->totalDisputas);

    int soma = 0;
    for (int i=0; i<j->qtdeJogadores; i++){
        soma += obtemMonstrosDerrotadosJogador(j->jogadores[i]);
    }
    printf("- Monstros derrotados: %d\n", soma);

    if (j->vencedor == NULL){
        printf("- Situacao: EM ANDAMENTO\n");
    } else {
        printf("- Situacao: VENCEDOR %s\n", obtemNomeJogador(j->vencedor));
    }

    printf("-------------------------------\n");

    for (int i = 0; i < j->qtdeJogadores; i++){
        printRelatorioJogador(j->jogadores[i]);
    }

    printf("===============================\n");
}

void imprimeRankingJogo(Jogo *j){
    Jogador **copias = malloc(j->qtdeJogadores * sizeof(Jogador *));
    if (!copias)
        return;

    printf("=========== RANKING ===========\n");

    for (int i = 0; i < j->qtdeJogadores; i++){
        copias[i] = copiaJogador(j->jogadores[i]);
    }

    qsort(copias, j->qtdeJogadores, sizeof(Jogador *), comparaOrdJogador);

    for (int i = 0; i < j->qtdeJogadores; i++){
        printRankingJogador(copias[i], i + 1);
    }

    for (int i = 0; i < j->qtdeJogadores; i++){
        desalocaJogador(copias[i]);
    }

    printf("===============================\n");

    free(copias);
}

void leMapaJogo(Jogo *j){
    char palavra[20];

    scanf(" %*s %*s");

    scanf(" %19s", palavra);

    while (strcmp(palavra, "FIM") != 0){

        if (strcmp(palavra, "OURO") == 0){
            Ouro *o = leOuro();
            if (o){
                insereCelulaMapa(j->mapa, o, executaOuro, imprimeOuro, desalocaOuro);
            }
        }

        if (strcmp(palavra, "MONSTRO") == 0){
            Monstro *o = leMonstro();
            if (o){
                insereCelulaMapa(j->mapa, o, executaMonstro, imprimeMonstro, desalocaMonstro);
            }
        }

        if (strcmp(palavra, "AVANCA") == 0){
            Avanca *o = leAvanca();
            if (o){
                insereCelulaMapa(j->mapa, o, executaAvanca, imprimeAvanca, desalocaAvanca);
            }
        }

        if (strcmp(palavra, "VOLTA") == 0){
            Volta *o = leVolta();
            if (o){
                insereCelulaMapa(j->mapa, o, executaVolta, imprimeVolta, desalocaVolta);
            }
        }

        if (strcmp(palavra, "ITEM") == 0){
            Item *o = leItem();
            if (o){
                insereCelulaMapa(j->mapa, o, executaItem, imprimeItem, desalocaItem);
            }
        }

        if (strcmp(palavra, "VAZIA") == 0){
            insereCelulaMapa(j->mapa, NULL, executaVazia, imprimeVazia, desalocaVazia);
        }

        scanf(" %19s", palavra);
    }

    scanf(" %*s"); 
}

/* devolve 1 se o jogador ficou na casa, 0 se perdeu a disputa e recuou */
static int chegaNaCasa(Jogo *j, Jogador *atual, int destino){
    Jogador *ocupante = obtemOcupanteMapa(j->mapa, destino);

    if (ocupante == NULL){
        moveJogadorMapa(j->mapa, atual, destino);
        return 1;
    }

    j->totalDisputas++;

    if (venceDisputaJogador(atual, ocupante)){
        incrementaDisputasVencidasJogador(atual);
        retiraJogadorMapa(j->mapa, atual);
        recuaJogadorMapa(j->mapa, ocupante, destino);
        moveJogadorMapa(j->mapa, atual, destino);
        return 1;
    }

    incrementaDisputasVencidasJogador(ocupante);
    retiraJogadorMapa(j->mapa, atual);
    recuaJogadorMapa(j->mapa, atual, destino);
    return 0;
}

static void fazJogada(Jogo *j){
    Jogador *atual = j->jogadores[j->proximo];

    int dado = RolaDado();
    int destino = obtemPosicaoJogador(atual) + dado;

    incrementaJogadasJogador(atual);
    j->totalJogadas++;

    int fim = obtemPosicaoFimMapa(j->mapa);
    if (destino >= fim){
        moveJogadorMapa(j->mapa, atual, fim);
        j->vencedor = atual;
        return;
    }

    int ficou = chegaNaCasa(j, atual, destino);

    if (ficou){
        Celula *celula = obtemCelulaMapa(j->mapa, destino);
        int desloc = executaAcaoCelula(celula, atual);

        if (desloc == RECUO_CELULA){
            recuaJogadorMapa(j->mapa, atual, destino);
        } else if (desloc != 0) {
            int novo = destino + desloc;

            if (novo <= 0){
                moveJogadorMapa(j->mapa, atual, 0);
            } else if (novo >= fim){
                moveJogadorMapa(j->mapa, atual, fim);
                j->vencedor = atual;
            } else {
                chegaNaCasa(j, atual, novo);
            }
        }
    }

    j->proximo = (j->proximo + 1) % j->qtdeJogadores;
}

void rolagemJogo(Jogo *j, int n){
    if (j->qtdeJogadores == 0){
        return;
    }

    for (int i = 0; i < n; i++){
        if (j->vencedor != NULL)
            break;
        fazJogada(j);
    }
}