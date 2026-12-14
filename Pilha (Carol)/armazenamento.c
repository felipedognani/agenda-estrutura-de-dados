#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "armazenamento.h"
#include "iterador.h"
#include "tarefa.h"

#define TAMANHO_LINHA 512
#define TAMANHO_MAX_TITULO 200

/* Retira os terminadores de linha (LF e, se presente, CR). */
static void remover_fim_de_linha(char *linha)
{
    size_t tamanho = strlen(linha);

    while (tamanho > 0 &&
           (linha[tamanho - 1] == '\n' || linha[tamanho - 1] == '\r')) {
        linha[--tamanho] = '\0';
    }
}

/*
 * Interpreta uma linha do arquivo.
 * Retorna 1 para uma linha valida, 0 para uma linha invalida.
 */
static int interpretar_linha(char *linha,
                             char *tipo,
                             Prioridade *prioridade,
                             int *data,
                             char **titulo)
{
    char *fim = NULL;
    char *inicio_numero;
    long valor;

    if (linha == NULL || tipo == NULL || prioridade == NULL ||
        data == NULL || titulo == NULL) {
        return 0;
    }

    if ((linha[0] != 'A' && linha[0] != 'F') || linha[1] != '|') {
        return 0;
    }

    *tipo = linha[0];

    inicio_numero = linha + 2;
    errno = 0;
    valor = strtol(inicio_numero, &fim, 10);
    if (inicio_numero == fim || errno == ERANGE || *fim != '|' ||
        valor < PRIORIDADE_URGENTE || valor > PRIORIDADE_TRANQUILO) {
        return 0;
    }
    *prioridade = (Prioridade) valor;

    if (*tipo == 'F') {
        inicio_numero = fim + 1;
        errno = 0;
        valor = strtol(inicio_numero, &fim, 10);
        if (inicio_numero == fim || errno == ERANGE || *fim != '|' ||
            valor <= 0 || valor > INT_MAX) {
            return 0;
        }
        *data = (int) valor;
        *titulo = fim + 1;
    } else {
        *data = 0;
        *titulo = fim + 1;
    }

    if ((*titulo)[0] == '\0' ||
        strlen(*titulo) > TAMANHO_MAX_TITULO ||
        strchr(*titulo, '|') != NULL) {
        return 0;
    }

    return 1;
}

Status armazenamento_salvar(const char *caminho,
                            Lista *agenda,
                            const Pilha *feito)
{
    FILE *arquivo;
    Iterador *iterador;
    Status resultado = STATUS_OK;

    if (caminho == NULL || agenda == NULL || feito == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }

    arquivo = fopen(caminho, "w");
    if (arquivo == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }

    iterador = iterador_criar(agenda);
    if (iterador == NULL) {
        (void) fclose(arquivo);
        return STATUS_ERRO_ALOCACAO;
    }

    /* Salva as tarefas pendentes na mesma ordem da agenda. */
    while (iterador_valido(iterador)) {
        Tarefa *tarefa = (Tarefa *) iterador_obter(iterador);
        const char *titulo;

        if (tarefa == NULL) {
            resultado = STATUS_ERRO_PARAMETRO;
            break;
        }

        titulo = tarefa_titulo(tarefa);
        if (titulo == NULL ||
            fprintf(arquivo, "A|%d|%s\n",
                    (int) tarefa_prioridade(tarefa), titulo) < 0) {
            resultado = STATUS_ERRO_PARAMETRO;
            break;
        }

        iterador_proximo(iterador);
    }

    iterador_destruir(&iterador);

    /*
     * pilha_espiar(0) consulta o topo. Para gravar do fundo para o topo,
     * percorremos os indices em ordem decrescente.
     */
    if (resultado == STATUS_OK) {
        for (size_t i = pilha_tamanho(feito); i > 0; --i) {
            Tarefa *tarefa = (Tarefa *) pilha_espiar(feito, i - 1);
            const char *titulo;

            if (tarefa == NULL) {
                resultado = STATUS_ERRO_PARAMETRO;
                break;
            }

            titulo = tarefa_titulo(tarefa);
            if (titulo == NULL ||
                fprintf(arquivo, "F|%d|%d|%s\n",
                        (int) tarefa_prioridade(tarefa),
                        tarefa_data_conclusao(tarefa), titulo) < 0) {
                resultado = STATUS_ERRO_PARAMETRO;
                break;
            }
        }
    }

    if (fclose(arquivo) != 0 && resultado == STATUS_OK) {
        resultado = STATUS_ERRO_PARAMETRO;
    }

    return resultado;
}

Status armazenamento_carregar(const char *caminho,
                              Lista *agenda,
                              Pilha *feito)
{
    FILE *arquivo;
    char linha[TAMANHO_LINHA];

    if (caminho == NULL || agenda == NULL || feito == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }

    errno = 0;
    arquivo = fopen(caminho, "r");
    if (arquivo == NULL) {
        /* Arquivo ausente significa primeiro uso, nao um erro. */
        if (errno == ENOENT) {
            return STATUS_OK;
        }
        return STATUS_ERRO_PARAMETRO;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        size_t tamanho = strlen(linha);
        char tipo;
        Prioridade prioridade;
        int data;
        char *titulo = NULL;
        Tarefa *tarefa;
        Status status;

        /*
         * Uma linha valida cabe com folga no buffer. Se o buffer encheu
         * sem encontrar quebra de linha, descartamos o restante da linha.
         */
        if (tamanho == sizeof(linha) - 1 &&
            (tamanho == 0 || linha[tamanho - 1] != '\n')) {
            int caractere;
            while ((caractere = fgetc(arquivo)) != '\n' && caractere != EOF) {
                /* descarta uma linha excessivamente longa */
            }
            continue;
        }

        remover_fim_de_linha(linha);

        if (!interpretar_linha(linha, &tipo, &prioridade, &data, &titulo)) {
            continue;
        }

        tarefa = tarefa_criar(titulo, prioridade);
        if (tarefa == NULL) {
            /* Linha invalida ou falha de alocacao: conforme o contrato, ignora. */
            continue;
        }

        if (tipo == 'A') {
            status = lista_inserir_fim(agenda, tarefa);
        } else {
            tarefa_concluir(tarefa, data);
            status = pilha_empilhar(feito, tarefa);
        }

        if (status != STATUS_OK) {
            tarefa_destruir(tarefa);
            (void) fclose(arquivo);
            return STATUS_ERRO_ALOCACAO;
        }
    }

    if (ferror(arquivo)) {
        (void) fclose(arquivo);
        return STATUS_ERRO_PARAMETRO;
    }

    if (fclose(arquivo) != 0) {
        return STATUS_ERRO_PARAMETRO;
    }

    return STATUS_OK;
}
