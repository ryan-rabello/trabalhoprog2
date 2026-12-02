#ifndef _ACAO_VOLTA_H_
#define _ACAO_VOLTA_H_

#include "jogador.h"

typedef struct Volta Volta;

/**
 * @brief Aloca dinamicamente uma ação do tipo Volta e guarda nela o n
 * @param n Quantidade de casas a voltar
 * @return Ponteiro para o Volta criado
 */
Volta *criaVolta(int n);

/**
 * @brief Lê da entrada padrão, na mesma linha, a quantidade de casas a voltar (a palavra Volta
 * já deve ter sido lida) e cria o Volta com criaVolta
 * @return Ponteiro para o Volta criado
 */
Volta *leVolta();

/**
 * @brief Converte o dado genérico para Volta. O jogador volta n casas.
 * @param dado Ponteiro genérico para o Volta
 * @param j Jogador que parou na célula
 * @return retorna o deslocamento -n, sem alterar o jogador
 */
int executaVolta(void *dado, Jogador *j);

/**
 * @brief Converte o dado genérico para Volta e imprime, sem quebra de linha:
 * "VOLTA <n>". Ex: "VOLTA 10"
 * @param dado Ponteiro genérico para o Volta
 */
void imprimeVolta(void *dado);

/**
 * @brief Converte o dado genérico para Volta e libera a memória alocada para ele
 * @param dado Ponteiro genérico para o Volta
 */
void desalocaVolta(void *dado);

#endif // _ACAO_VOLTA_H_
