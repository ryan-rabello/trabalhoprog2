#ifndef _ACAO_OURO_H_
#define _ACAO_OURO_H_

#include "jogador.h"

typedef struct Ouro Ouro;

/**
 * @brief Aloca dinamicamente uma ação do tipo OURO e guarda nela a qtde de moedas
 * @param moedas Quantidade de ouro
 * @return Ponteiro para o ouro criado
 */
Ouro *criaOuro(int qtde);

/**
 * @brief Lê da entrada padrão, na mesma linha, a quantidade de ouro (a palavra OURO
 * já deve ter sido lida) e cria o Ouro com criaOuro
 * @return Ponteiro para o ouro criado
 */
Ouro *leOuro();

/**
 * @brief Converte o dado genérico para ouro. O jogador coleta o ouro.
 * @param dado Ponteiro genérico para o ouro
 * @param j Jogador que parou na célula
 * @return 0 se o jogador vencer ou RECUO_CELULA se perder
 */
int executaOuro(void *dado, Jogador *j);

/**
 * @brief Converte o dado genérico para ouro e imprime, sem quebra de linha:
 * "OURO <ouro>". Ex: "OURO 10"
 * @param dado Ponteiro genérico para o ouro
 */
void imprimeOuro(void *dado);

/**
 * @brief Converte o dado genérico para ouro e libera a memória alocada para ele
 * @param dado Ponteiro genérico para o ouro
 */
void desalocaOuro(void *dado);

#endif // _ACAO_OURO_H_
