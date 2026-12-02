#ifndef _ACAO_ITEM_H_
#define _ACAO_ITEM_H_

#include "jogador.h"

#define MAX_TAM_NOME_ITEM 21

typedef struct Item Item;

/**
 * @brief Aloca dinamicamente uma ação do tipo Item e guarda nela o nome (copiado), o preço e o bônus
 * @param nome Nome do Item
 * @param preco Preço do Item
 * @param bonus Bonus do Item
 * @return Ponteiro para o Item criado
 */
Item *criaItem(char *nome, int preco, int bonus);

/**
 * @brief Lê da entrada padrão, na mesma linha, o nome, o preço e o bônus do Item (a palavra ITEM
 * já deve ter sido lida) e cria o Item com criaItem.
 * @return Ponteiro para o Item criado
 */
Item *leItem();

/**
 * @brief Converte o dado genérico para Item. Se o jogador possuir ouro suficiente, ele 
 * compra o item automaticamente (não há opção de recusar): o preço é descontado do seu ouro 
 * e o bônus é somado à sua força. Caso contrário, nada acontece.
 * @param dado Ponteiro genérico para o Item
 * @param j Jogador que parou na célula
 * @return 0 (a compra nunca desloca nem faz recuar)
 */
int executaItem(void *dado, Jogador *j);

/**
 * @brief Converte o dado genérico para Item e imprime, sem quebra de linha:
 * "ITEM <nome> (P:<preço> F:+<força>)". Ex: "ITEM ESPADA (P:3 F:+10)"
 * @param dado Ponteiro genérico para o Item
 */
void imprimeItem(void *dado);

/**
 * @brief Converte o dado genérico para Item e libera a memória alocada para ele
 * @param dado Ponteiro genérico para o Item
 */
void desalocaItem(void *dado);

#endif // _ACAO_ITEM_H_
