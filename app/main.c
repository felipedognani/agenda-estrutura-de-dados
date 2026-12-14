#include "app.h"
#include "armazenamento.h"
#include "lista.h"
#include "pilha.h"
#include "status.h"
#include "tarefa.h"

#include <stdio.h>

int main(void)
{
    int codigo = 0;
    Status status;
    Lista *agenda = lista_criar();
    Pilha *feito = pilha_criar();

    if (agenda == NULL || feito == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria.\n");
        codigo = 1;
    } else {
        status = armazenamento_carregar("agenda.dat", agenda, feito);

        if (status != STATUS_OK) {
            fprintf(stderr, "Erro: nao foi possivel carregar agenda.dat.\n");
            codigo = 1;
        } else {
            app_saudar();
            app_mostrar_feito_ontem(feito);
            app_imprimir_agenda(agenda);

            app_executar(agenda, feito);

                        /* Salvar antes de destruir as estruturas. */
            status = armazenamento_salvar("agenda.dat", agenda, feito);
            if (status != STATUS_OK) {
                fprintf(stderr, "Erro: nao foi possivel salvar agenda.dat.\n");
                codigo = 1;
            }
        }
    }

    /* As funcoes de destruicao aceitam ponteiros NULL. */
    lista_destruir(&agenda, tarefa_destruir);
    pilha_destruir(&feito, tarefa_destruir);

    return codigo;
}

