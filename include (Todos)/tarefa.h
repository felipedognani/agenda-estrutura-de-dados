#ifndef TAREFA_H
#define TAREFA_H

#include <stdbool.h>   /* bool */

/**
 * @file tarefa.h
 * @brief TAD Tarefa: título, prioridade e data de conclusão.
 *
 * Datas são inteiros no formato AAAAMMDD (ex.: 20261126).
 * O valor 0 significa "sem data", ou seja, tarefa pendente.
 */

/**
 * @brief Prioridade de uma tarefa.
 *
 * Quanto menor o número, mais importante a tarefa e mais perto do topo
 * da agenda ela fica.
 */
typedef enum {
    PRIORIDADE_URGENTE   = 0,
    PRIORIDADE_MEDIO     = 1,
    PRIORIDADE_TRANQUILO = 2
} Prioridade;

typedef struct tarefa Tarefa;   /* tipo opaco, definido em tarefa.c */

/**
 * @brief Cria uma tarefa pendente.
 *
 * A tarefa guarda uma cópia própria do título, então quem chamou pode
 * reutilizar ou liberar a string original.
 *
 * @param titulo     texto da tarefa (não pode ser NULL nem vazio)
 * @param prioridade PRIORIDADE_URGENTE, PRIORIDADE_MEDIO ou
 *                   PRIORIDADE_TRANQUILO
 * @return a nova tarefa, ou NULL se algum parâmetro for inválido ou a
 *         alocação falhar
 */
Tarefa *tarefa_criar(const char *titulo, Prioridade prioridade);

/**
 * @brief Libera a tarefa e o título dela.
 *
 * Recebe void * para servir de callback em lista_destruir e pilha_destruir.
 * O ponteiro de quem chamou NÃO é alterado e não deve mais ser usado.
 *
 * @param t tarefa a destruir (se NULL, não faz nada)
 */
void tarefa_destruir(void *t);

/**
 * @brief Consulta o título.
 *
 * A string pertence à tarefa: não altere nem libere. Ela vale até a
 * tarefa ser destruída.
 *
 * @param t tarefa
 * @return o título, ou NULL se t for NULL
 */
const char *tarefa_titulo(const Tarefa *t);

/**
 * @brief Consulta a prioridade.
 *
 * @param t tarefa
 * @return a prioridade, ou PRIORIDADE_TRANQUILO se t for NULL
 */
Prioridade tarefa_prioridade(const Tarefa *t);

/**
 * @brief Converte uma prioridade em texto.
 *
 * @param p prioridade
 * @return "URGENTE", "MEDIO" ou "TRANQUILO"; "?" para qualquer outro valor.
 *         A string é fixa: não altere nem libere.
 */
const char *tarefa_prioridade_nome(Prioridade p);

/**
 * @brief Marca a tarefa como concluída na data informada.
 *
 * Se a tarefa já estiver concluída, a data é substituída.
 * Se t for NULL ou data <= 0, não faz nada.
 * A função não verifica se a data existe no calendário.
 *
 * @param t    tarefa
 * @param data data de conclusão no formato AAAAMMDD
 */
void tarefa_concluir(Tarefa *t, int data);

/**
 * @brief Informa se a tarefa foi concluída.
 *
 * @param t tarefa
 * @return true se concluída; false se pendente ou se t for NULL
 */
bool tarefa_concluida(const Tarefa *t);

/**
 * @brief Consulta a data de conclusão.
 *
 * @param t tarefa
 * @return a data no formato AAAAMMDD; 0 se pendente ou se t for NULL
 */
int tarefa_data_conclusao(const Tarefa *t);

#endif /* TAREFA_H */