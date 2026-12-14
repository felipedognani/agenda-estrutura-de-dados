#ifndef ITERADOR_H
#define ITERADOR_H

#include <stdbool.h>   /* bool */
#include <stddef.h>    /* size_t */
#include "lista.h"     /* Lista */
#include "status.h"    /* Status */

/**
 * @file iterador.h
 * @brief TAD Iterador: percorre uma Lista e insere/remove no meio dela.
 *
 * O iterador aponta para um elemento da lista (o "atual"). Ele é VÁLIDO
 * quando há um elemento atual e INVÁLIDO quando está parado na sentinela
 * (lista vazia, ou o percurso passou do fim ou do início).
 *
 * A posição do atual é contada a partir de 0. Com o iterador inválido,
 * o índice é igual ao tamanho da lista.
 *
 * @warning Modifique a lista por um único iterador de cada vez. Depois de
 * inserir ou remover (por outro iterador ou pelas funções de lista.h), não
 * reaproveite iteradores antigos: o índice pode ficar errado e o ponteiro
 * pode ficar solto. Destrua o iterador antigo e crie outro.
 *
 * @warning O iterador deve ser destruído antes da lista que ele percorre.
 */

typedef struct iterador Iterador;   /* tipo opaco, definido em iterador.c */

/**
 * @brief Cria um iterador posicionado no primeiro elemento da lista.
 *
 * Se a lista estiver vazia, o iterador nasce inválido, com índice 0.
 *
 * @param l lista a percorrer (não pode ser NULL)
 * @return o novo iterador, ou NULL se l for NULL ou a alocação falhar
 */
Iterador *iterador_criar(Lista *l);

/**
 * @brief Destrói o iterador e põe *it = NULL.
 *
 * Não altera a lista nem libera os itens dela.
 *
 * @param it endereço do ponteiro do iterador (it ou *it podem ser NULL)
 */
void iterador_destruir(Iterador **it);

/**
 * @brief Volta o iterador para o primeiro elemento (índice 0).
 *
 * Se a lista estiver vazia, o iterador fica inválido.
 *
 * @param it iterador (se NULL, não faz nada)
 */
void iterador_reiniciar(Iterador *it);

/**
 * @brief Informa se há um elemento atual.
 *
 * @param it iterador
 * @return true se há elemento atual; false se it for NULL ou se estiver
 *         parado na sentinela
 */
bool iterador_valido(const Iterador *it);

/**
 * @brief Consulta o item atual, sem removê-lo.
 *
 * @param it iterador
 * @return o item atual, ou NULL se it for NULL ou inválido
 */
void *iterador_obter(const Iterador *it);

/**
 * @brief Consulta a posição do atual, contada a partir de 0.
 *
 * @param it iterador
 * @return o índice do atual; o tamanho da lista se o iterador for inválido;
 *         0 se it for NULL
 */
size_t iterador_indice(const Iterador *it);

/**
 * @brief Avança para o próximo elemento.
 *
 * Ao avançar a partir do último, o iterador fica inválido.
 * Se it for NULL ou já estiver inválido, não faz nada.
 *
 * @param it iterador
 */
void iterador_proximo(Iterador *it);

/**
 * @brief Volta para o elemento anterior.
 *
 * Ao voltar a partir do primeiro, o iterador fica inválido (e o índice passa
 * a ser o tamanho da lista). Se it for NULL ou já estiver inválido, não faz
 * nada; para percorrer de novo, use iterador_reiniciar().
 *
 * @param it iterador
 */
void iterador_anterior(Iterador *it);

/**
 * @brief Insere um item imediatamente antes do atual.
 *
 * O atual continua sendo o mesmo elemento e o índice aumenta em 1.
 * Se o iterador estiver inválido (inclusive em lista vazia), o item é
 * inserido no FIM da lista e o iterador continua inválido.
 *
 * @param it   iterador (não pode ser NULL)
 * @param item ponteiro a guardar (não pode ser NULL)
 * @return STATUS_OK, STATUS_ERRO_PARAMETRO ou STATUS_ERRO_ALOCACAO
 *         (em caso de erro, a lista e o iterador não mudam)
 */
Status iterador_inserir_antes(Iterador *it, void *item);

/**
 * @brief Remove o elemento atual e avança para o seguinte.
 *
 * O índice não muda. Se o removido era o último, o iterador fica inválido.
 * O item NÃO é liberado: quem chamou passa a ser responsável por ele.
 *
 * @param it iterador
 * @return o item removido, ou NULL se it for NULL ou inválido
 */
void *iterador_remover(Iterador *it);

#endif /* ITERADOR_H */