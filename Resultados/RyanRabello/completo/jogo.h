#ifndef _JOGO_H_
#define _JOGO_H_

typedef struct Jogo Jogo;

/**
 * @brief Aloca dinamicamente um jogo, já com o mapa vazio e sem jogadores
 * @return Ponteiro para o jogo criado
 */
Jogo *criaJogo();

/**
 * @brief Le o mapa 
 * @param j O jogo
 */
void leMapaJogo(Jogo *j);

/**
 * @brief lê um jogador (o J já foi lido) e o cadastra na ordem de chegada; ignora se o nome já existir
 * @param j O jogo
 */
void cadastraJogadorJogo(Jogo *j);

/**
 * @brief Executa até n jogadas, na ordem de cadastro; para se alguém alcançar o Fim; ignora se a partida já terminou
 * @param j O jogo
 * @param n quantidade de jogadas a executar
 */
void rolagemJogo(Jogo *j, int n);

/**
 * @brief Imprime o estado
 * @param j O jogo
 */
void imprimeEstadoJogo(Jogo *j);

/**
 * @brief Imprime o ranking
 * @param j O jogo
 */
void imprimeRankingJogo(Jogo *j);

/**
 * @brief Imprime o relatorio
 * @param j O jogo
 */
void imprimeRelatorioJogo(Jogo *j);

/**
 * @brief Desaloca o jogo
 * @param j O jogo
 */
void desalocaJogo(Jogo *j);

#endif // _JOGO_H_
