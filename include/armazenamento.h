#ifndef ARMAZENAMENTO_H
#define ARMAZENAMENTO_H
 
#include "lista.h"   /* para Lista */
#include "pilha.h"   /* para Pilha */
#include "status.h"  /* para Status */
 
/** @file armazenamento.h
 *  @brief Persistência da agenda e das tarefas feitas em arquivo texto.
 *
 *  Formato do arquivo (uma tarefa por linha):
 *  @code
 *  A|prioridade|titulo             tarefa pendente (agenda)
 *  F|prioridade|AAAAMMDD|titulo    tarefa feita
 *  @endcode
 *
 *  - A prioridade é o número do enum: 0 (urgente), 1 (médio) ou 2 (tranquilo).
 *  - As linhas "A" seguem a ordem em que as tarefas aparecem na agenda.
 *  - As linhas "F" vão da mais antiga para a mais recente, para que a mais
 *    recente termine no topo da pilha ao carregar.
 *  - O título não pode conter '|' nem quebra de linha e tem no máximo
 *    200 bytes. Quem valida é app_adicionar().
 */
 
/**
 * @brief Carrega as tarefas de um arquivo para a agenda e a pilha de feitas.
 *
 * As tarefas lidas são acrescentadas ao que já existe nas estruturas.
 * Linhas em formato inválido (inclusive "F" com data <= 0) são ignoradas.
 * Se o arquivo não existir
 * (primeiro uso), nada é alterado e a função devolve STATUS_OK.
 *
 * @param caminho caminho do arquivo (não pode ser NULL)
 * @param agenda  lista que recebe as pendentes (não pode ser NULL)
 * @param feito   pilha que recebe as feitas (não pode ser NULL)
 * @return STATUS_OK em caso de sucesso ou arquivo inexistente;
 *         STATUS_ERRO_PARAMETRO se algum ponteiro for NULL ou se o arquivo
 *         existir mas não puder ser aberto;
 *         STATUS_ERRO_ALOCACAO se faltar memória ao inserir uma tarefa
 *         (as tarefas carregadas antes da falha permanecem nas estruturas).
 */
Status armazenamento_carregar(const char *caminho, Lista *agenda, Pilha *feito);
 
/**
 * @brief Salva a agenda e a pilha de feitas em um arquivo, sobrescrevendo-o.
 *
 * Não modifica a agenda nem a pilha. A agenda é recebida sem const apenas
 * porque é percorrida com um Iterador.
 *
 * @param caminho caminho do arquivo (não pode ser NULL)
 * @param agenda  tarefas pendentes (não pode ser NULL)
 * @param feito   tarefas feitas (não pode ser NULL)
 * @return STATUS_OK em caso de sucesso;
 *         STATUS_ERRO_PARAMETRO se algum ponteiro for NULL ou se o arquivo
 *         não puder ser aberto para escrita;
 *         STATUS_ERRO_ALOCACAO se não for possível criar o iterador.
 */
Status armazenamento_salvar(const char *caminho, Lista *agenda, const Pilha *feito);
 
#endif /* ARMAZENAMENTO_H */