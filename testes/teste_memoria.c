
#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

int alocacoes = 0;
int liberacoes = 0;

/* Contabiliza todas as alocacoes */
void *contar_malloc(size_t tamanho) {
    void *p = malloc(tamanho);

    if (p != NULL) {
        alocacoes++;
    }

    return p;
}

/* Contabiliza todas as liberacoes */
void contar_free(void *p) {
    if (p != NULL) {
        liberacoes++;
        free(p);
    }
}

int main(void) {
    printf("=== TESTE COMPLETO DE MEMORIA ===\n");

    Lista *lista = lista_criar();

    int *a = contar_malloc(sizeof(int));
    int *b = contar_malloc(sizeof(int));
    int *c = contar_malloc(sizeof(int));

    if (lista == NULL || a == NULL || b == NULL || c == NULL) {
        printf("Falha na alocacao.\n");
        return 1;
    }

    *a = 10;
    *b = 20;
    *c = 30;

    lista_inserir_fim(lista, a);
    lista_inserir_fim(lista, b);
    lista_inserir_fim(lista, c);

    printf("Alocacoes: %d\n", alocacoes);
    printf("Liberacoes antes da destruicao: %d\n", liberacoes);

    lista_destruir(&lista, contar_free);

    printf("\nAlocacoes totais: %d\n", alocacoes);
    printf("Liberacoes totais: %d\n", liberacoes);

    printf("Lista destruida: %s\n",
           lista == NULL ? "SIM" : "NAO");

    if (alocacoes == liberacoes && lista == NULL) {
        printf("\nTODAS AS ALOCACOES FORAM LIBERADAS!\n");
    } else {
        printf("\nATENCAO: EXISTEM ALOCACOES NAO LIBERADAS!\n");
    }

    return 0;
}
