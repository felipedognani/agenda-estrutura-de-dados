#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>
#include <stddef.h>
#include "status.h"

/** @file pilha.h
 *  @brief É uma TAD Pilha que possui itens genéricos (void *) com operações de criar,
 *         empilhar, desempilhar, consultar e destruir. No projeto, guarda as
 *         tarefas concluídas, com a mais recente no topo. */

/**
 * @brief Pilha de itens genéricos: o último a entrar é o primeiro a sair.
 * NULL não é um item válido, por isso NULL pode indicar "pilha vazia" nos
 * retornos. A struct é definida só em pilha.c (tipo opaco), logo não precisamos ficar alterando tudo sempre
 */
typedef struct pilha Pilha;

/**
 * @brief Verifica se a pilha está vazia
 * @param p É a pilha a consultar, pode ser NULL
 * @return true se não houver itens ou se p for NULL, false se houver itens
 */
bool   pilha_vazia(const Pilha *p);

/**
 * @brief Informa o tamanho da pilha
 * @param p É a pilha que estamos consultando o tamanho, pode ser NULL
 * @return Retorna a quantidade de itens da pilha, se for NULL, devolve 0
 */
size_t pilha_tamanho(const Pilha *p);

/**
 * @brief Mostra o item que está no topo sem tirar da pilha
 * @param p É a pilha da qual estamos vendo o item do topo, pode ser NULL
 * @return Devolve um ponteiro do topo que não deve ser liberado, se pilha vazia ou p NULL, devolve NULL 
 */
void  *pilha_topo(const Pilha *p);

/**
 * @brief Mostra o item da posição que você escolher, item não é removido
 * @param p É a pilha a qual estamos escolhendo o item, pode ser NULL
 * @param i É a posição do item contado a partir do topo, vai de 0 a tamanho-1
 * @return Devolve o ponteiro para o item dessa posição que não deve ser liberado, i muito grande ou p = NULL, devolve NULL
 */
void *pilha_espiar(const Pilha *p, size_t i);


/**
 * @brief Cria uma pilha vazia
 * @return ponteiro para a nova pilha, ou NULL se faltar memória; quem a
 *         recebe é responsável por liberá-la com pilha_destruir
 */
Pilha *pilha_criar(void);

/**
 * @brief Libera a pilha e, se precisar, os itens que restam nela
 * @param p      endereço do ponteiro da pilha, no final, *p vira NULL
 *               (p e *p podem ser NULL, e nesse caso não acontece nada)
 * @param liberar Libera cada item restante (ex.: tarefa_destruir),
 *               caso seja NULL, os itens não são liberados
 */
void pilha_destruir(Pilha **p, void (*liberar)(void *));

/**
 * @brief Coloca o item no topo da pilha, que cresce sozinha
 * @param p    pilha que recebe o item, que não pode ser NULL
 * @param item item a guardar (não pode ser NULL), caso certo, passa a
 *             pertencer à pilha
 * @return STATUS_OK se empilhou; STATUS_ERRO_PARAMETRO se p ou item for NULL;
 *         STATUS_ERRO_ALOCACAO se faltou memória para crescer (a pilha
 *         permanece intacta e o item continua sendo de quem chamou)
 */
Status pilha_empilhar(Pilha *p, void *item);

/**
 * @brief Retira o item do topo da pilha e o devolve
 * @param p pilha a qual retirar o item que pode ser NULL
 * @return ponteiro para o item que estava no topo, que vira de quem
 *         o recebeu (deve liberar quando não precisar mais); NULL se
 *         a pilha estiver vazia ou p for NULL
 */
void *pilha_desempilhar(Pilha *p);



#endif /* PILHA_H */