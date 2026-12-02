#ifndef _ACAO_AVANCA_H_
#define _ACAO_AVANCA_H_

#include "jogador.h"

typedef struct Avanca Avanca;

/**
 * @brief Aloca dinamicamente uma ação do tipo Avança e guarda nela o n
 * @param n Quantidade de casas a avançar
 * @return Ponteiro para o Avança criado
 */
Avanca *criaAvanca(int n);

/**
 * @brief Lê da entrada padrão, na mesma linha, a quantidade de casas a avançar (a palavra AVANÇA
 * já deve ter sido lida) e cria o Avança com criaAvanca
 * @return Ponteiro para o Avança criado
 */
Avanca *leAvanca();

/**
 * @brief Converte o dado genérico para Avança. O jogador avança n casas.
 * @param dado Ponteiro genérico para o Avança
 * @param j Jogador que parou na célula
 * @return retorna o deslocamento +n, sem alterar o jogador
 */
int executaAvanca(void *dado, Jogador *j);

/**
 * @brief Converte o dado genérico para Avança e imprime, sem quebra de linha:
 * "AVANCA <n>". Ex: "AVANCA 10"
 * @param dado Ponteiro genérico para o Avança
 */
void imprimeAvanca(void *dado);

/**
 * @brief Converte o dado genérico para Avança e libera a memória alocada para ele
 * @param dado Ponteiro genérico para o Avança
 */
void desalocaAvanca(void *dado);

#endif // _ACAO_AVANCA_H_
