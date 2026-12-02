#include <stdio.h>
#include <string.h>
#include "jogo.h"

int main(){
    Jogo *jogo = criaJogo();
    if (!jogo) return 0;

    leMapaJogo(jogo);

    char cmd[20];
    char pedido[20];
    int n;

    while (scanf(" %19s", cmd) == 1){
        if (strcmp(cmd, "J") == 0){
            cadastraJogadorJogo(jogo);
        } 

        if (strcmp(cmd, "ROLAGEM") == 0){
            scanf(" %d", &n);
            rolagemJogo(jogo, n);
        }

        if (strcmp(cmd, "E") == 0){
            scanf(" %19s", pedido);

            if (strcmp(pedido, "ESTADO") == 0){
                imprimeEstadoJogo(jogo);
            }

            if (strcmp(pedido, "RANKING") == 0){
                imprimeRankingJogo(jogo);
            }

            if (strcmp(pedido, "RELATORIO") == 0){
                imprimeRelatorioJogo(jogo);
            }
        }

        if (strcmp(cmd, "F") == 0){
            break;
        }
    }

    desalocaJogo(jogo);

    return 0;
}