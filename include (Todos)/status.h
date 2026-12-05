#ifndef STATUS_H
#define STATUS_H
/** @file status.h
* @brief Define os códigos de retorno das funções */

typedef enum {
    STATUS_OK = 0, /**< Operação concluída com sucesso! */
    STATUS_ERRO_ALOCACAO, /**< Malloc/realloc falhou, estrutura permanece intacta */
    STATUS_ERRO_PARAMETRO, /**< Parâmetro inválido, lista, pilha ou item NULL*/
    STATUS_ERRO_VAZIA, /**< Operação inválida pela estrutura estar vazia */
    STATUS_ERRO_POSICAO /**< Erro, posição inexistente ou negativa*/
} Status;

#endif /* STATUS_H */


