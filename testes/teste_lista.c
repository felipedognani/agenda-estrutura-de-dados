
#include <stdio.h>
#include <assert.h>
#include "lista.h"
#include <stdlib.h>

int main(void) {

    printf("=== TESTANDO TAD LISTA ===\n\n");

    // 1. Testar criação
    printf("Teste 1: Criacao da lista\n");

    Lista *lista = lista_criar();

    assert(lista != NULL);
    assert(lista_esta_vazia(lista));
    assert(lista_tamanho(lista) == 0);

    printf("OK! Lista criada e vazia.\n\n");


    // 2. Testar inserções
    printf("Teste 2: Insercoes\n");

    int a = 10;
    int b = 20;
    int c = 30;

    assert(lista_inserir_fim(lista, &a) == STATUS_OK);
    assert(lista_inserir_inicio(lista, &b) == STATUS_OK);
    assert(lista_inserir_fim(lista, &c) == STATUS_OK);

    assert(lista_tamanho(lista) == 3);
    assert(!lista_esta_vazia(lista));

    printf("OK! Tres elementos inseridos.\n\n");


    // 3. Testar consultas
    printf("Teste 3: Consultas\n");

    assert(*(int *)lista_consultar_inicio(lista) == 20);
    assert(*(int *)lista_consultar_fim(lista) == 30);

    printf("Primeiro elemento: %d\n",
           *(int *)lista_consultar_inicio(lista));

    printf("Ultimo elemento: %d\n",
           *(int *)lista_consultar_fim(lista));

    printf("OK! Consultas funcionando.\n\n");


    // 4. Testar remoção do início
    printf("Teste 4: Remocao do inicio\n");

    int *removido = lista_remover_inicio(lista);

    assert(removido == &b);
    assert(lista_tamanho(lista) == 2);
    assert(*(int *)lista_consultar_inicio(lista) == 10);

    printf("Elemento removido: %d\n", *removido);
    printf("OK! Remocao do inicio funcionando.\n\n");


    // 5. Testar remoção do fim
    printf("Teste 5: Remocao do fim\n");

    removido = lista_remover_fim(lista);

    assert(removido == &c);
    assert(lista_tamanho(lista) == 1);
    assert(*(int *)lista_consultar_fim(lista) == 10);

    printf("Elemento removido: %d\n", *removido);
    printf("OK! Remocao do fim funcionando.\n\n");


    // 6. Testar remoção do último elemento
    printf("Teste 6: Remover ultimo elemento\n");

    removido = lista_remover_inicio(lista);

    assert(removido == &a);
    assert(lista_tamanho(lista) == 0);
    assert(lista_esta_vazia(lista));

    printf("OK! Lista voltou a ficar vazia.\n\n");


    // 7. Testar operações em lista vazia
    printf("Teste 7: Operacoes em lista vazia\n");

    assert(lista_remover_inicio(lista) == NULL);
    assert(lista_remover_fim(lista) == NULL);
    assert(lista_consultar_inicio(lista) == NULL);
    assert(lista_consultar_fim(lista) == NULL);

    printf("OK! Operacoes em lista vazia funcionando.\n\n");


    // 8. Testar parâmetros inválidos
    printf("Teste 8: Parametros invalidos\n");

    assert(lista_inserir_inicio(NULL, &a) == STATUS_ERRO_PARAMETRO);
    assert(lista_inserir_fim(lista, NULL) == STATUS_ERRO_PARAMETRO);

    printf("OK! Parametros invalidos identificados.\n\n");


    // 9. Testar destruição com vários elementos
printf("Teste 9: Destruicao da lista\n");

int *n1 = malloc(sizeof(int));
int *n2 = malloc(sizeof(int));
int *n3 = malloc(sizeof(int));

assert(n1 != NULL && n2 != NULL && n3 != NULL);

*n1 = 10;
*n2 = 20;
*n3 = 30;

assert(lista_inserir_fim(lista, n1) == STATUS_OK);
assert(lista_inserir_fim(lista, n2) == STATUS_OK);
assert(lista_inserir_fim(lista, n3) == STATUS_OK);

lista_destruir(&lista, free);

assert(lista == NULL);

printf("OK! Lista e elementos destruidos.\n\n");

    return 0;
}
