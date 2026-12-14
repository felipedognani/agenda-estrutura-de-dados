#ifndef APP_H
#define APP_H
 
#include <stddef.h>  /* para size_t */
#include "lista.h"   /* para Lista */
#include "pilha.h"   /* para Pilha */
#include "status.h"  /* para Status */
#include "tarefa.h"  /* para Prioridade */
 
/** @file app.h
 *  @brief Funções da aplicação: mensagens, comandos e menu da agenda.
 *
 *  Os números informados pelo usuário começam em 1 (1 = topo da agenda).
 */
 
/**
 * @brief Mostra uma saudação de acordo com a hora local.
 *
 * Das 5h às 11h59 "Bom dia", das 12h às 17h59 "Boa tarde" e nos demais
 * horários "Boa noite", seguida do convite para registrar as tarefas do dia.
 */
void app_saudar(void);
 
/**
 * @brief Imprime as tarefas concluídas ontem.
 *
 * Se não houver nenhuma, avisa o usuário. Não modifica a pilha.
 *
 * @param feito pilha de tarefas feitas (não pode ser NULL)
 */
void app_mostrar_feito_ontem(const Pilha *feito);
 
/**
 * @brief Imprime as tarefas concluídas hoje.
 *
 * Se não houver nenhuma, avisa o usuário. Não modifica a pilha.
 *
 * @param feito pilha de tarefas feitas (não pode ser NULL)
 */
void app_mostrar_feito_hoje(const Pilha *feito);
 
/**
 * @brief Imprime as tarefas pendentes, numeradas a partir de 1.
 *
 * Cada linha mostra número, prioridade e título. Se a agenda estiver vazia,
 * avisa o usuário. Não modifica a lista (é recebida sem const apenas porque
 * é percorrida com um Iterador).
 *
 * @param agenda lista de tarefas pendentes (não pode ser NULL)
 */
void app_imprimir_agenda(Lista *agenda);
 
/**
 * @brief Cria uma tarefa e a insere na agenda conforme a prioridade.
 *
 * A agenda fica ordenada em urgentes, médias e tranquilas. Dentro da mesma
 * prioridade, vale a ordem de chegada.
 *
 * @param agenda     lista de tarefas pendentes (não pode ser NULL)
 * @param titulo     texto da tarefa: não pode ser NULL nem vazio, não pode
 *                   conter '|' nem quebra de linha, máximo de 200 bytes
 * @param prioridade prioridade da tarefa (valor do enum Prioridade)
 * @return STATUS_OK em caso de sucesso;
 *         STATUS_ERRO_PARAMETRO se algum argumento for inválido;
 *         STATUS_ERRO_ALOCACAO se faltar memória (a agenda fica intacta).
 */
Status app_adicionar(Lista *agenda, const char *titulo, Prioridade prioridade);
 
/**
 * @brief Remove da agenda, e destrói, a tarefa de número informado.
 *
 * @param agenda lista de tarefas pendentes (não pode ser NULL)
 * @param numero posição da tarefa, começando em 1
 * @return STATUS_OK em caso de sucesso;
 *         STATUS_ERRO_PARAMETRO se agenda for NULL;
 *         STATUS_ERRO_POSICAO se numero for 0 ou não existir;
 *         STATUS_ERRO_VAZIA se a agenda estiver vazia;
 *         STATUS_ERRO_ALOCACAO se não for possível criar o iterador.
 */
Status app_remover(Lista *agenda, size_t numero);
 
/**
 * @brief Move uma tarefa da agenda para a pilha de feitas.
 *
 * A tarefa recebe a data de hoje como data de conclusão. Se não for possível
 * empilhá-la, ela volta para a mesma posição da agenda, sem data. Se nem a
 * devolução for possível, a tarefa é destruída para não vazar memória.
 *
 * @param agenda lista de tarefas pendentes (não pode ser NULL)
 * @param feito  pilha de tarefas feitas (não pode ser NULL)
 * @param numero posição da tarefa, começando em 1
 * @return STATUS_OK em caso de sucesso;
 *         STATUS_ERRO_PARAMETRO se agenda ou feito forem NULL;
 *         STATUS_ERRO_POSICAO se numero for 0 ou não existir;
 *         STATUS_ERRO_VAZIA se a agenda estiver vazia;
 *         STATUS_ERRO_ALOCACAO se faltar memória.
 */
Status app_concluir(Lista *agenda, Pilha *feito, size_t numero);
 
/**
 * @brief Executa o laço do menu até o usuário sair.
 *
 * O laço termina com a opção 0 ou no fim da entrada (Ctrl+D). Esta função
 * não salva nem destrói as estruturas: isso é responsabilidade da main.
 *
 * @param agenda lista de tarefas pendentes (não pode ser NULL)
 * @param feito  pilha de tarefas feitas (não pode ser NULL)
 */
void app_executar(Lista *agenda, Pilha *feito);
 
#endif /* APP_H */