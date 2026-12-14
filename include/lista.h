#ifndef LISTA_H
#define LISTA_H

/** @file lista.h
 *  @brief TAD Lista: duplamente encadeada, circular, com nó sentinela.
 */

#include <stddef.h>
#include <stdbool.h>
#include "status.h"

/**
 * @brief Tipo opaco que representa uma lista.
 */
typedef struct lista Lista;

/**
 * @brief Cria uma nova lista vazia.
 *
 * @return Ponteiro para a lista criada ou NULL caso ocorra
 * falha na alocação de memória.
 */
Lista *lista_criar(void);

/**
 * @brief Destrói uma lista e libera sua memória.
 *
 * @param l Ponteiro para o ponteiro da lista.
 * @param liberar Função opcional utilizada para liberar a memória
 * dos elementos armazenados. Se for NULL, os elementos não serão liberados.
 *
 * Se l ou *l forem NULL, a função não realiza nenhuma operação.
 * Ao final, o ponteiro da lista será definido como NULL.
 */
void lista_destruir(Lista **l, void (*liberar)(void *));

/**
 * @brief Insere um elemento no início da lista.
 *
 * @param l Ponteiro para a lista.
 * @param item Ponteiro para o elemento a ser inserido.
 *
 * @return STATUS_OK se a inserção for realizada com sucesso.
 * @return STATUS_ERRO_PARAMETRO se l ou item forem NULL.
 * @return STATUS_ERRO_ALOCACAO se ocorrer falha na alocação de memória.
 */
Status lista_inserir_inicio(Lista *l, void *item);

/**
 * @brief Insere um elemento no fim da lista.
 *
 * @param l Ponteiro para a lista.
 * @param item Ponteiro para o elemento a ser inserido.
 *
 * @return STATUS_OK se a inserção for realizada com sucesso.
 * @return STATUS_ERRO_PARAMETRO se l ou item forem NULL.
 * @return STATUS_ERRO_ALOCACAO se ocorrer falha na alocação de memória.
 */
Status lista_inserir_fim(Lista *l, void *item);

/**
 * @brief Remove o primeiro elemento da lista.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o elemento removido ou NULL se a lista
 * estiver vazia ou se l for NULL.
 *
 * @note Remove o nó, mas não libera a memória do elemento armazenado.
 */
void *lista_remover_inicio(Lista *l);

/**
 * @brief Remove o último elemento da lista.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o elemento removido ou NULL se a lista
 * estiver vazia ou se l for NULL.
 *
 * @note Remove o nó, mas não libera a memória do elemento armazenado.
 */
void *lista_remover_fim(Lista *l);

/**
 * @brief Consulta o primeiro elemento da lista sem removê-lo.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o primeiro elemento ou NULL se a lista
 * estiver vazia ou se l for NULL.
 */
void *lista_consultar_inicio(const Lista *l);

/**
 * @brief Consulta o último elemento da lista sem removê-lo.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o último elemento ou NULL se a lista
 * estiver vazia ou se l for NULL.
 */
void *lista_consultar_fim(const Lista *l);

/**
 * @brief Consulta a quantidade de elementos da lista.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Quantidade de elementos armazenados ou 0 se l for NULL.
 */
size_t lista_tamanho(const Lista *l);

/**
 * @brief Verifica se a lista está vazia.
 *
 * @param l Ponteiro para a lista.
 *
 * @return true se a lista estiver vazia ou se l for NULL.
 * @return false caso contrário.
 */
bool lista_vazia(const Lista *l);

#endif /* LISTA_H */