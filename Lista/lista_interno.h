#ifndef LISTA_INTERNO_H
#define LISTA_INTERNO_H
 
/** @file lista_interno.h
 *  @brief Parte privada da Lista: structs e operações sobre nós.
 *         Só lista.c e iterador.c podem incluir este arquivo.
 */
 
#include "lista.h"
 
/**
 * @brief Define um nó da lista duplamente encadeada.
 *
 * Cada nó armazena um ponteiro para um elemento,
 * um ponteiro para o nó anterior e outro para o próximo.
 */
typedef struct no {
    void *item;
    struct no *anterior;
    struct no *proximo;
} No;
 
/**
 * @brief Define a estrutura interna da lista.
 *
 * A lista possui um nó sentinela E um contador
 * que armazena a quantidade de elementos.
 */
struct lista {
    No *sentinela;
    size_t tamanho;
};
 
/**
 * @brief Insere um novo nó antes de uma posição específica.
 *
 * @param l Ponteiro para a lista.
 * @param pos Ponteiro para o nó antes do qual será feita a inserção.
 * @param item Ponteiro para o elemento que será armazenado.
 *
 * @return Ponteiro para o novo nó ou NULL se ocorrer algum erro.
 */
No *lista_interno_inserir_antes(Lista *l, No *pos, void *item);
 
/**
 * @brief Remove um nó específico da lista.
 *
 * @param l Ponteiro para a lista.
 * @param no Ponteiro para o nó que será removido.
 *
 * @return Ponteiro para o elemento armazenado no nó removido,
 * ou NULL se ocorrer algum erro.
 *
 * @note A função libera a memória do nó, mas não do elemento armazenado.
 */
void *lista_interno_remover_no(Lista *l, No *no);
 
#endif /* LISTA_INTERNO_H */
 