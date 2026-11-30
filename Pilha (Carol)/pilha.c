
#include <stdlib.h>
#include <stdint.h>
#include "pilha.h"

struct pilha {
    void **itens;
    size_t tamanho;
    size_t capacidade;
};

// Verifica se a pilha esta vazia
bool pilha_vazia(const Pilha *p) {
    if (p == NULL || p->tamanho == 0)
        return true;

    return false;
}

// Retorna a quantidade de itens
size_t pilha_tamanho(const Pilha *p) {
    if (p == NULL)
        return 0;

    return p->tamanho;
}

// Consulta o topo sem remover
void *pilha_topo(const Pilha *p) {
    if (pilha_vazia(p))
        return NULL;

    return p->itens[p->tamanho - 1];
}

// Consulta uma posicao a partir do topo
void *pilha_espiar(const Pilha *p, size_t i) {
    if (p == NULL || i >= p->tamanho)
        return NULL;

    return p->itens[p->tamanho - 1 - i];
}

// Cria uma pilha vazia
Pilha *pilha_criar(void) {
    Pilha *p = malloc(sizeof(Pilha));

    if (p == NULL)
        return NULL;

    p->capacidade = 8;
    p->tamanho = 0;

    p->itens = malloc(p->capacidade * sizeof(void *));

    if (p->itens == NULL) {
        free(p);
        return NULL;
    }

    return p;
}

// Destroi a pilha
void pilha_destruir(Pilha **p, void (*liberar)(void *)) {
    if (p == NULL || *p == NULL)
        return;

    if (liberar != NULL) {
        for (size_t i = 0; i < (*p)->tamanho; i++) {
            liberar((*p)->itens[i]);
        }
    }

    free((*p)->itens);
    free(*p);

    *p = NULL;
}

// Insere um item no topo
Status pilha_empilhar(Pilha *p, void *item) {
    if (p == NULL || item == NULL)
        return STATUS_ERRO_PARAMETRO;

    if (p->tamanho == p->capacidade) {

        if (p->capacidade > SIZE_MAX / sizeof(void *) / 2)
            return STATUS_ERRO_ALOCACAO;

        void **novo = realloc(
            p->itens,
            2 * p->capacidade * sizeof(void *)
        );

        if (novo == NULL)
            return STATUS_ERRO_ALOCACAO;

        p->itens = novo;
        p->capacidade *= 2;
    }

    p->itens[p->tamanho] = item;
    p->tamanho++;

    return STATUS_OK;
}

// Remove e retorna o item do topo
void *pilha_desempilhar(Pilha *p) {
    if (pilha_vazia(p))
        return NULL;

    p->tamanho--;

    return p->itens[p->tamanho];
}
