#include <stdlib.h>
#include <string.h>
#include "tarefa.h"

struct tarefa {
    char *titulo;          /* cópia própria */
    Prioridade prioridade;
    int data_conclusao;    /* AAAAMMDD; 0 = pendente */
};

Tarefa *tarefa_criar(const char *titulo, Prioridade prioridade)
{
    if (titulo == NULL || titulo[0] == '\0')
        return NULL;

    if (prioridade != PRIORIDADE_URGENTE &&
        prioridade != PRIORIDADE_MEDIO &&
        prioridade != PRIORIDADE_TRANQUILO)
        return NULL;

    Tarefa *t = malloc(sizeof *t);
    if (t == NULL)
        return NULL;

    t->titulo = malloc(strlen(titulo) + 1);
    if (t->titulo == NULL) {
        free(t);
        return NULL;
    }
    strcpy(t->titulo, titulo);

    t->prioridade = prioridade;
    t->data_conclusao = 0;
    return t;
}

void tarefa_destruir(void *t)
{
    Tarefa *x = (Tarefa *) t;

    if (x == NULL)
        return;

    free(x->titulo);
    free(x);
}

const char *tarefa_titulo(const Tarefa *t)
{
    if (t != NULL)
        return t->titulo;
    else
        return NULL;
}

Prioridade tarefa_prioridade(const Tarefa *t)
{
    if (t != NULL)
        return t->prioridade;
    else
        return PRIORIDADE_TRANQUILO;
}

const char *tarefa_prioridade_nome(Prioridade p)
{
    switch (p) {
    case PRIORIDADE_URGENTE:
        return "URGENTE";
    case PRIORIDADE_MEDIO:
        return "MEDIO";
    case PRIORIDADE_TRANQUILO:
        return "TRANQUILO";
    default:
        return "?";
    }
}

void tarefa_concluir(Tarefa *t, int data)
{
    if (t != NULL && data > 0)
        t->data_conclusao = data;
}

bool tarefa_concluida(const Tarefa *t)
{
    if (t != NULL && t->data_conclusao != 0)
        return true;
    else
        return false;
}

int tarefa_data_conclusao(const Tarefa *t)
{
    if (t != NULL)
        return t->data_conclusao;
    else
        return 0;
}