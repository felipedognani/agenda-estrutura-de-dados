#include "app.h"

#include "iterador.h"
#include "relogio.h"

#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_MAX_TITULO 200
#define TAMANHO_LINHA_NUMERO 128
#define TAMANHO_BUFFER_TITULO (TAMANHO_MAX_TITULO + 2)

/* Lê uma linha completa. Retorna 1 em sucesso, 0 em fim da entrada e -1
 * quando a linha excede a capacidade do buffer. */
static int ler_linha(const char *mensagem, char *buffer, size_t capacidade)
{
    size_t tamanho;
    int caractere;

    if (mensagem != NULL) {
        printf("%s", mensagem);
        fflush(stdout);
    }

    if (buffer == NULL || capacidade < 2) {
        return -1;
    }

    if (fgets(buffer, (int)capacidade, stdin) == NULL) {
        return 0;
    }

    tamanho = strlen(buffer);

    if (tamanho > 0 && buffer[tamanho - 1] == '\n') {
        buffer[--tamanho] = '\0';
    } else {
        /* Se a linha não coube no buffer, descarta o restante. Se o próximo
         * caractere for apenas o '\n', a linha coube exatamente. */
        caractere = getchar();
        if (caractere != '\n' && caractere != EOF) {
            while (caractere != '\n' && caractere != EOF) {
                caractere = getchar();
            }
            return -1;
        }
    }

    /* Também aceita entradas terminadas em CRLF. */
    if (tamanho > 0 && buffer[tamanho - 1] == '\r') {
        buffer[--tamanho] = '\0';
    }

    return 1;
}

static bool analisar_inteiro(const char *texto, long *valor)
{
    char *fim;
    long resultado;

    if (texto == NULL || valor == NULL) {
        return false;
    }

    while (isspace((unsigned char)*texto)) {
        texto++;
    }

    if (*texto == '\0') {
        return false;
    }

    errno = 0;
    resultado = strtol(texto, &fim, 10);
    if (texto == fim || errno == ERANGE) {
        return false;
    }

    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    if (*fim != '\0') {
        return false;
    }

    *valor = resultado;
    return true;
}

static bool analisar_posicao(const char *texto, size_t *numero)
{
    char *fim;
    unsigned long long resultado;

    if (texto == NULL || numero == NULL) {
        return false;
    }

    while (isspace((unsigned char)*texto)) {
        texto++;
    }

    if (*texto == '\0' || *texto == '-') {
        return false;
    }

    errno = 0;
    resultado = strtoull(texto, &fim, 10);
    if (texto == fim || errno == ERANGE || resultado > (unsigned long long)SIZE_MAX) {
        return false;
    }

    while (isspace((unsigned char)*fim)) {
        fim++;
    }

    if (*fim != '\0') {
        return false;
    }

    *numero = (size_t)resultado;
    return true;
}

static void mostrar_resultado(Status s)
{
    switch (s) {
        case STATUS_OK:
            puts("Operacao realizada com sucesso.");
            break;
        case STATUS_ERRO_ALOCACAO:
            puts("Sem memoria.");
            break;
        case STATUS_ERRO_PARAMETRO:
            puts("Parametro invalido.");
            break;
        case STATUS_ERRO_VAZIA:
            puts("A agenda esta vazia.");
            break;
        case STATUS_ERRO_POSICAO:
            puts("Numero invalido.");
            break;
        default:
            puts("Ocorreu um erro inesperado.");
            break;
    }
}

static void imprimir_feito_da_data(const Pilha *feito, int data,
                                   const char *descricao)
{
    size_t i;
    bool encontrou = false;

    for (i = 0; feito != NULL && i < pilha_tamanho(feito); i++) {
        Tarefa *t = (Tarefa *)pilha_espiar(feito, i);

        if (t != NULL && tarefa_data_conclusao(t) == data) {
            printf("- [%s] %s\n",
                   tarefa_prioridade_nome(tarefa_prioridade(t)),
                   tarefa_titulo(t));
            encontrou = true;
        }
    }

    if (!encontrou) {
        printf("Nenhuma tarefa concluida %s.\n", descricao);
    }
}

void app_saudar(void)
{
    int hora = relogio_hora();

    if (hora >= 5 && hora < 12) {
        puts("Bom dia! Coloque as suas tarefas de hoje.");
    } else if (hora >= 12 && hora < 18) {
        puts("Boa tarde! Coloque as suas tarefas de hoje.");
    } else {
        puts("Boa noite! Coloque as suas tarefas de hoje.");
    }
}

void app_mostrar_feito_ontem(const Pilha *feito)
{
    puts("Tarefas concluidas ontem:");
    imprimir_feito_da_data(feito, relogio_ontem(), "ontem");
}

void app_mostrar_feito_hoje(const Pilha *feito)
{
    puts("Tarefas concluidas hoje:");
    imprimir_feito_da_data(feito, relogio_hoje(), "hoje");
}

void app_imprimir_agenda(Lista *agenda)
{
    Iterador *it;

    if (agenda == NULL) {
        puts("Agenda indisponivel.");
        return;
    }

    if (lista_vazia(agenda)) {
        puts("Agenda vazia.");
        return;
    }

    it = iterador_criar(agenda);
    if (it == NULL) {
        puts("Nao foi possivel percorrer a agenda: sem memoria.");
        return;
    }

    puts("Agenda:");
    while (iterador_valido(it)) {
        Tarefa *t = (Tarefa *)iterador_obter(it);

        if (t != NULL) {
            printf("%2zu. [%s] %s\n",
                   iterador_indice(it) + 1,
                   tarefa_prioridade_nome(tarefa_prioridade(t)),
                   tarefa_titulo(t));
        }

        iterador_proximo(it);
    }

    iterador_destruir(&it);
}

Status app_adicionar(Lista *agenda, const char *titulo, Prioridade prioridade)
{
    Tarefa *t;
    Iterador *it;
    Status resultado;
    size_t tamanho;

    if (agenda == NULL || titulo == NULL || titulo[0] == '\0' ||
        (prioridade != PRIORIDADE_URGENTE &&
         prioridade != PRIORIDADE_MEDIO &&
         prioridade != PRIORIDADE_TRANQUILO)) {
        return STATUS_ERRO_PARAMETRO;
    }

    tamanho = strlen(titulo);
    if (tamanho > TAMANHO_MAX_TITULO ||
        strchr(titulo, '|') != NULL ||
        strchr(titulo, '\n') != NULL ||
        strchr(titulo, '\r') != NULL) {
        return STATUS_ERRO_PARAMETRO;
    }

    t = tarefa_criar(titulo, prioridade);
    if (t == NULL) {
        return STATUS_ERRO_ALOCACAO;
    }

    it = iterador_criar(agenda);
    if (it == NULL) {
        tarefa_destruir(t);
        return STATUS_ERRO_ALOCACAO;
    }

    while (iterador_valido(it)) {
        Tarefa *atual = (Tarefa *)iterador_obter(it);

        if (atual == NULL || tarefa_prioridade(atual) > prioridade) {
            break;
        }

        iterador_proximo(it);
    }

    resultado = iterador_inserir_antes(it, t);
    if (resultado != STATUS_OK) {
        tarefa_destruir(t);
    }

    iterador_destruir(&it);
    return resultado;
}

Status app_remover(Lista *agenda, size_t numero)
{
    Iterador *it;
    Tarefa *t;
    size_t i;

    if (agenda == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }
    if (numero == 0) {
        return STATUS_ERRO_POSICAO;
    }
    if (lista_vazia(agenda)) {
        return STATUS_ERRO_VAZIA;
    }
    if (numero > lista_tamanho(agenda)) {
        return STATUS_ERRO_POSICAO;
    }

    it = iterador_criar(agenda);
    if (it == NULL) {
        return STATUS_ERRO_ALOCACAO;
    }

    for (i = 1; i < numero && iterador_valido(it); i++) {
        iterador_proximo(it);
    }

    if (!iterador_valido(it)) {
        iterador_destruir(&it);
        return STATUS_ERRO_POSICAO;
    }

    t = (Tarefa *)iterador_remover(it);
    iterador_destruir(&it);

    if (t == NULL) {
        return STATUS_ERRO_POSICAO;
    }

    tarefa_destruir(t);
    return STATUS_OK;
}

Status app_concluir(Lista *agenda, Pilha *feito, size_t numero)
{
    Iterador *it = NULL;
    Tarefa *t;
    Status resultado;
    size_t i;
    bool era_topo;

    if (agenda == NULL || feito == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }
    if (numero == 0) {
        return STATUS_ERRO_POSICAO;
    }
    if (lista_vazia(agenda)) {
        return STATUS_ERRO_VAZIA;
    }
    if (numero > lista_tamanho(agenda)) {
        return STATUS_ERRO_POSICAO;
    }

    era_topo = (numero == 1);

    if (era_topo) {
        t = (Tarefa *)lista_remover_inicio(agenda);
    } else {
        it = iterador_criar(agenda);
        if (it == NULL) {
            return STATUS_ERRO_ALOCACAO;
        }

        for (i = 1; i < numero && iterador_valido(it); i++) {
            iterador_proximo(it);
        }

        if (!iterador_valido(it)) {
            iterador_destruir(&it);
            return STATUS_ERRO_POSICAO;
        }

        t = (Tarefa *)iterador_remover(it);
    }

    if (t == NULL) {
        iterador_destruir(&it);
        return STATUS_ERRO_POSICAO;
    }

    resultado = pilha_empilhar(feito, t);
    if (resultado == STATUS_OK) {
        tarefa_concluir(t, relogio_hoje());
    } else {
        Status retorno;

        if (era_topo) {
            retorno = lista_inserir_inicio(agenda, t);
        } else {
            retorno = iterador_inserir_antes(it, t);
        }

        if (retorno != STATUS_OK) {
            tarefa_destruir(t);
        }
    }

    iterador_destruir(&it);
    return resultado;
}

void app_executar(Lista *agenda, Pilha *feito)
{
    char linha[TAMANHO_LINHA_NUMERO];
    char titulo[TAMANHO_BUFFER_TITULO];
    int leitura;

    if (agenda == NULL || feito == NULL) {
        fprintf(stderr, "Erro: estruturas da aplicacao invalidas.\n");
        return;
    }

    for (;;) {
        long opcao;

        puts("\n===== AGENDA =====");
        puts("1) Ver agenda          4) Concluir tarefa (1 = topo)");
        puts("2) Adicionar tarefa    5) Ver feito de hoje");
        puts("3) Remover tarefa      6) Ver feito de ontem");
        puts("0) Sair");

        leitura = ler_linha("Opcao: ", linha, sizeof(linha));
        if (leitura == 0) {
            break;
        }
        if (leitura < 0 || !analisar_inteiro(linha, &opcao)) {
            puts("Opcao invalida.");
            continue;
        }

        switch (opcao) {
            case 0:
                return;

            case 1:
                app_imprimir_agenda(agenda);
                break;

            case 2: {
                long prioridade_digitada;
                Prioridade prioridade;

                leitura = ler_linha("Titulo da tarefa: ", titulo, sizeof(titulo));
                if (leitura == 0) {
                    return;
                }
                if (leitura < 0) {
                    puts("Titulo muito longo (maximo 200 bytes).");
                    break;
                }

                leitura = ler_linha(
                    "Prioridade (1=urgente, 2=medio, 3=tranquilo): ",
                    linha, sizeof(linha));
                if (leitura == 0) {
                    return;
                }
                if (leitura < 0 || !analisar_inteiro(linha, &prioridade_digitada) ||
                    prioridade_digitada < 1 || prioridade_digitada > 3) {
                    puts("Numero invalido.");
                    break;
                }

                if (prioridade_digitada == 1) {
                    prioridade = PRIORIDADE_URGENTE;
                } else if (prioridade_digitada == 2) {
                    prioridade = PRIORIDADE_MEDIO;
                } else {
                    prioridade = PRIORIDADE_TRANQUILO;
                }

                {
                    Status s = app_adicionar(agenda, titulo, prioridade);
                    if (s == STATUS_OK) {
                        puts("Tarefa adicionada!");
                    } else {
                        mostrar_resultado(s);
                    }
                }
                break;
            }

            case 3:
            case 4: {
                size_t numero;
                Status s;
                const char *pergunta = (opcao == 3)
                    ? "Numero da tarefa para remover: "
                    : "Numero da tarefa para concluir: ";

                leitura = ler_linha(pergunta, linha, sizeof(linha));
                if (leitura == 0) {
                    return;
                }
                if (leitura < 0 || !analisar_posicao(linha, &numero)) {
                    puts("Numero invalido.");
                    break;
                }

                if (opcao == 3) {
                    s = app_remover(agenda, numero);
                    if (s == STATUS_OK) {
                        puts("Tarefa removida!");
                    } else {
                        mostrar_resultado(s);
                    }
                } else {
                    s = app_concluir(agenda, feito, numero);
                    if (s == STATUS_OK) {
                        puts("Tarefa concluida!");
                    } else {
                        mostrar_resultado(s);
                    }
                }
                break;
            }

            case 5:
                app_mostrar_feito_hoje(feito);
                break;

            case 6:
                app_mostrar_feito_ontem(feito);
                break;

            default:
                puts("Opcao invalida.");
                break;
        }
    }
}
