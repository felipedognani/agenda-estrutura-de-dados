#include <stdlib.h>
#include "iterador.h"
#include "../lista/lista_interno.h"

struct iterador {
    Lista *lista;
    No *atual;        /* == lista->sentinela quando inválido */
    size_t indice;    /* 0-based; == tamanho quando inválido */
};

Iterador *iterador_criar(Lista *l)
{
    if (l == NULL)
        return NULL;

    Iterador *it = malloc(sizeof *it);
    if (it == NULL)
        return NULL;

    it->lista = l;
    iterador_reiniciar(it);
    return it;
}

void iterador_destruir(Iterador **it)
{
    if (it == NULL)
        return;

    free(*it);
    *it = NULL;
}

void iterador_reiniciar(Iterador *it)
{
    if (it == NULL)
        return;

    it->atual = it->lista->sentinela->proximo;
    it->indice = 0;
}

bool iterador_valido(const Iterador *it)
{
    return it != NULL && it->atual != it->lista->sentinela;
}

void *iterador_obter(const Iterador *it)
{
    if (iterador_valido(it))
        return it->atual->item;
    else
        return NULL;
}

size_t iterador_indice(const Iterador *it)
{
    if (it != NULL)
        return it->indice;
    else
        return 0;
}

void iterador_proximo(Iterador *it)
{
    if (!iterador_valido(it))
        return;

    it->atual = it->atual->proximo;
    it->indice++;
}

void iterador_anterior(Iterador *it)
{
    if (!iterador_valido(it))
        return;

    it->atual = it->atual->anterior;
    if (it->atual == it->lista->sentinela)
        it->indice = it->lista->tamanho;
    else
        it->indice--;
}

Status iterador_inserir_antes(Iterador *it, void *item)
{
    if (it == NULL || item == NULL)
        return STATUS_ERRO_PARAMETRO;

    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return STATUS_ERRO_ALOCACAO;

    novo->item = item;
    novo->anterior = it->atual->anterior;
    novo->proximo = it->atual;
    it->atual->anterior->proximo = novo;
    it->atual->anterior = novo;

    it->lista->tamanho++;
    it->indice++;
    return STATUS_OK;
}

void *iterador_remover(Iterador *it)
{
    if (!iterador_valido(it))
        return NULL;

    No *removido = it->atual;
    void *item = removido->item;

    removido->anterior->proximo = removido->proximo;
    removido->proximo->anterior = removido->anterior;
    it->atual = removido->proximo;
    it->lista->tamanho--;

    free(removido);
    return item;
}