#include <stdlib.h> // disponibiliza malloc, free
#include "lista_interno.h" // estrutura lista , tipo No e funções internas


/**
 * @brief Cria uma nova lista vazia.
 *
 * @return Ponteiro para a lista criada ou NULL caso ocorra
 * falha na alocação de memória.
 */
Lista *lista_criar(void){

    Lista *l = malloc(sizeof(Lista));
    if (l == NULL) {
        return NULL; // Falha na alocação de memória
    }

    // Cria o nó sentinela
    l->sentinela = malloc(sizeof(No));
    if (l->sentinela == NULL) {
        free(l); // Libera a memória da lista antes de retornar
        return NULL; // Falha na alocação de memória
    }

    // Inicializa o nó sentinela
    l->sentinela->item = NULL;
    l->sentinela->anterior = l->sentinela; // Aponta para si mesmo
    l->sentinela->proximo = l->sentinela;   // Aponta para si mesmo

    l->tamanho = 0; // Inicializa o tamanho da lista

    return l;


}

/**
 * @brief Destrói uma lista e libera sua memória.
 *
 * @param l Ponteiro para o ponteiro da lista.
 * @param liberar Função opcional utilizada para liberar a memória
 * dos elementos armazenados. Se for NULL, os elementos não serão liberados.
 *
 * Se l ou *l forem NULL, a função não realiza nenhuma operação.
 * Ao final, o ponteiro da lista será definido como NULL.
 */
void lista_destruir(Lista **l, void (*liberar)(void *)){

    if (l == NULL || *l == NULL) {
    return;

    }

    No *atual = (*l)->sentinela->proximo;

    while (atual != (*l)->sentinela) {
        No *proximo = atual->proximo;
        if (liberar != NULL) {
            liberar(atual->item);
        }
        free(atual);
        atual = proximo;
    }

    free((*l)->sentinela);
    free(*l);
    *l = NULL;
}



/**
 * @brief Insere um elemento no início da lista.
 *
 * @param l Ponteiro para a lista.
 * @param item Ponteiro para o elemento a ser inserido.
 *
 * @return STATUS_OK se a inserção for realizada com sucesso.
 * @return STATUS_ERRO_PARAMETRO se l ou item forem NULL.
 * @return STATUS_ERRO_ALOCACAO se ocorrer falha na alocação de memória.
 */
Status lista_inserir_inicio(Lista *l, void *item){

    if (l == NULL || item == NULL) {
        return STATUS_ERRO_PARAMETRO;
    }

    No *novo = lista_interno_inserir_antes(l, l->sentinela->proximo, item);

    if(novo == NULL){
        return STATUS_ERRO_ALOCACAO;
    }

    return STATUS_OK;

}

/**
 * @brief Insere um elemento no fim da lista.
 *
 * @param l Ponteiro para a lista.
 * @param item Ponteiro para o elemento a ser inserido.
 *
 * @return STATUS_OK se a inserção for realizada com sucesso.
 * @return STATUS_ERRO_PARAMETRO se l ou item forem NULL.
 * @return STATUS_ERRO_ALOCACAO se ocorrer falha na alocação de memória.
 */
Status lista_inserir_fim(Lista *l, void *item){

    if(l == NULL || item == NULL){
        return STATUS_ERRO_PARAMETRO;
    }

    No *novo = lista_interno_inserir_antes(l, l->sentinela, item);

    if(novo == NULL){
        return STATUS_ERRO_ALOCACAO;
    }

    return STATUS_OK;

}

/**
 * @brief Remove o primeiro elemento da lista.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o elemento removido ou NULL se a lista
 * estiver vazia ou se l for NULL.
 *
 * @note Remove o nó, mas não libera a memória do elemento armazenado.
 */
void *lista_remover_inicio(Lista *l){

    if(l == NULL || l->tamanho == 0){
        return NULL;
    }

    return lista_interno_remover_no(l, l->sentinela->proximo);

}

/**
 * @brief Remove o último elemento da lista.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o elemento removido ou NULL se a lista
 * estiver vazia ou se l for NULL.
 *
 * @note Remove o nó, mas não libera a memória do elemento armazenado.
 */
void *lista_remover_fim(Lista *l){



    if(l == NULL || l->tamanho == 0){
        return NULL;
    }

    return lista_interno_remover_no(l, l->sentinela->anterior);
}

/**
 * @brief Consulta o primeiro elemento da lista sem removê-lo.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o primeiro elemento ou NULL se a lista
 * estiver vazia ou se l for NULL.
 */
void *lista_consultar_inicio(const Lista *l){

  if(l == NULL || l->tamanho == 0){
        return NULL;
    }

    return l->sentinela->proximo->item;


}

/**
 * @brief Consulta o último elemento da lista sem removê-lo.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Ponteiro para o último elemento ou NULL se a lista
 * estiver vazia ou se l for NULL.
 */
void *lista_consultar_fim(const Lista *l){

    if(l == NULL || l->tamanho == 0){
        return NULL;
    }

    return l->sentinela->anterior->item;

}

/**
 * @brief Consulta a quantidade de elementos da lista.
 *
 * @param l Ponteiro para a lista.
 *
 * @return Quantidade de elementos armazenados ou 0 se l for NULL.
 */
size_t lista_tamanho(const Lista *l){


    if(l == NULL){
        return 0;
    }

    return l->tamanho;
}

/**
 * @brief Verifica se a lista está vazia.
 *
 * @param l Ponteiro para a lista.
 *
 * @return true se a lista estiver vazia ou se l for NULL.
 * @return false caso contrário.
 */
bool lista_esta_vazia(const Lista *l){


    if(l == NULL || l->tamanho == 0){
        return true;
    }

    return false;
}


No *lista_interno_inserir_antes(Lista *l, No *pos, void *item) {
    if (l == NULL || pos == NULL || item == NULL) {
        return NULL; // Parâmetro(s) inválido(s)
    }

    No *novo = malloc(sizeof(No)); // alocar espaço pro novo nó
    if (novo == NULL) {
        return NULL; // Falha na alocação de memória
    }

    //inicializando o nó
    novo->item = item; // Armazena o item no novo nó
    novo->anterior = pos->anterior; // Aponta para o nó anterior ao nó de referência
    novo->proximo = pos; // Aponta para o nó de referência

    //alterando os ponteiros do nó de referência e do nó anterior para incluir o novo nó na lista
    pos->anterior->proximo = novo; // o nó anterior aponta pro novo
    pos->anterior = novo; // o nó de referência aponta pro novo

    l->tamanho++; // soma 1 ao tamanho da lista

    return novo;
}


void *lista_interno_remover_no(Lista *l, No *no){

    if(l == NULL || no == NULL || l->tamanho == 0 || no == l->sentinela){

        return NULL;

    }

    void *item = no->item; // Armazena o item do nó a ser removido 

    no->anterior->proximo = no->proximo; // O nó anterior aponta para o próximo do nó a ser removido
    no->proximo->anterior = no->anterior; // O nó próximo aponta para o anterior do nó a ser removido
    free(no); // Libera a memória do nó

    l->tamanho--; // Decrementa o tamanho da lista
    return item;



}