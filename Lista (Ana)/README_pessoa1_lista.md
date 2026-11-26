# Pessoa 1 — Lista (`lista/`)

**Você vai criar:** o TAD `Lista` (duplamente encadeada, circular, com nó sentinela), o `status.h` e a infraestrutura de build do repositório.

| Arquivo | O que é |
|---|---|
| `include/status.h` | enum `Status` (você escreve) |
| `include/lista.h` | interface pública da lista (você escreve, na reunião de definição) |
| `lista/lista_interno.h` | **privado**: define `No` e `struct lista`; compartilhado só com a Pessoa 2 |
| `lista/lista.c` | implementação |
| `Makefile`, `.gitignore` (raiz) | build do projeto |

> **Você é a primeira da fila.** As Pessoas 2, 3 e 4 dependem da lista funcionando. Entregue cedo, mesmo que sem os extras.

---

## 1. Passo 1: escreva os headers (na reunião de definição, com todos)

Leia o `include/README.md` para o molde de header. A API da lista que o grupo vai adotar:

```c
/* include/status.h */
typedef enum {
    STATUS_OK = 0,
    STATUS_ERRO_ALOCACAO,
    STATUS_ERRO_PARAMETRO,
    STATUS_ERRO_VAZIA,
    STATUS_ERRO_POSICAO
} Status;

/* include/lista.h */
typedef struct lista Lista;

Lista *lista_criar(void);
void   lista_destruir(Lista **l, void (*liberar)(void *));
Status lista_inserir_inicio(Lista *l, void *item);
Status lista_inserir_fim(Lista *l, void *item);
void  *lista_remover_inicio(Lista *l);     /* NULL se vazia */
void  *lista_remover_fim(Lista *l);        /* NULL se vazia */
void  *lista_consultar_inicio(const Lista *l);
void  *lista_consultar_fim(const Lista *l);
size_t lista_tamanho(const Lista *l);
bool   lista_vazia(const Lista *l);
```

Escreva o comentário Doxygen de cada função dizendo o que devolve em cada erro (item `NULL`, lista vazia, falta de memória). `NULL` nunca é item válido.

## 2. Passo 2: combine com a Pessoa 2 o arquivo privado `lista/lista_interno.h`

O iterador precisa mexer nos nós da lista, mas ninguém de fora pode. Solução: um header **privado** só entre `lista.c` e `iterador.c`:

```c
#ifndef LISTA_INTERNO_H
#define LISTA_INTERNO_H
#include <stddef.h>

typedef struct no {
    void *item;
    struct no *anterior;
    struct no *proximo;
} No;

struct lista {
    No *sentinela;   /* nó sem item: sentinela->proximo = 1º, sentinela->anterior = último */
    size_t tamanho;
};
#endif
```

Combinem também **duas funções auxiliares internas** (declaradas em `lista_interno.h`, implementadas em `lista.c`) para o iterador reaproveitar sem duplicar código:

```c
/* Insere novo nó com `item` imediatamente ANTES de `pos` (pos pode ser a sentinela = fim).
   Atualiza l->tamanho. Devolve o nó criado, ou NULL se faltar memória. */
No *lista_interno_inserir_antes(Lista *l, No *pos, void *item);

/* Desliga `no`, libera o nó e atualiza l->tamanho. Devolve o item que estava nele. */
void *lista_interno_remover_no(Lista *l, No *no);
```

Com elas, as funções públicas viram quase uma linha cada, e o iterador também.

## 3. Como a lista funciona (desenhe no papel!)

Lista com 3 itens (A, B, C). `S` é a sentinela (nó sem item):

```
         ┌───────────────────────────────────────┐
         ▼                                       │
        [S] ◄──► [A] ◄──► [B] ◄──► [C] ◄──────────┘
   S->proximo = A (primeiro)      S->anterior = C (último)
```

Lista **vazia**: a sentinela aponta para si mesma (`S->proximo == S` e `S->anterior == S`).

O truque da sentinela: **nunca existe `if (lista vazia)` para ligar ponteiros**. Inserir e remover são sempre as mesmas duas linhas de religação, mesmo na lista vazia.

## 4. Passo 3: implemente (em `lista/lista.c`)

Inclua `<stdlib.h>`, `"lista.h"` e `"lista_interno.h"`.

### `lista_criar(void)`
1. `malloc` da `Lista`; se falhar, devolva `NULL`.
2. `malloc` do `No` sentinela; se falhar, **dê `free` na lista** e devolva `NULL`.
3. `sentinela->item = NULL`, `sentinela->proximo = sentinela->anterior = sentinela`; `tamanho = 0`.

### `lista_inserir_inicio` e `lista_inserir_fim`
- Valide: `l == NULL` ou `item == NULL` → `STATUS_ERRO_PARAMETRO`.
- Crie o nó novo (`malloc`; se falhar → `STATUS_ERRO_ALOCACAO`, **sem alterar a lista**).
- Para inserir `novo` entre `a` e `b`:
  ```c
  novo->anterior = a;  novo->proximo = b;
  a->proximo = novo;   b->anterior = novo;
  ```
- Início: `a = sentinela`, `b = sentinela->proximo`. Fim: `a = sentinela->anterior`, `b = sentinela`.
- `tamanho++` e `return STATUS_OK`.

### `lista_remover_inicio` e `lista_remover_fim`
- `l == NULL` ou lista vazia → devolva `NULL`.
- Nó a remover: `sentinela->proximo` (início) ou `sentinela->anterior` (fim).
- Guarde o `item`; religue os vizinhos (`no->anterior->proximo = no->proximo; no->proximo->anterior = no->anterior;`); `free(no)`; `tamanho--`; devolva o item.
- **A lista nunca dá `free` no item.** Quem remove recebe o item e decide o que fazer com ele.

### `lista_consultar_inicio`, `lista_consultar_fim`, `lista_tamanho`, `lista_vazia`
- Como as remoções, mas **sem remover**. Com `l == NULL`: `NULL`, `NULL`, `0` e `true`, respectivamente.

### `lista_destruir(Lista **l, void (*liberar)(void *))`
1. Se `l == NULL` ou `*l == NULL`, retorne (sem quebrar).
2. Percorra de `sentinela->proximo` até voltar à sentinela; em cada nó: se `liberar != NULL`, `liberar(no->item)`; depois `free(no)`. (Guarde o `proximo` **antes** de dar `free`!)
3. `free(sentinela)`, `free(*l)`, `*l = NULL`.

## 5. Erros comuns (confira antes de entregar)

- Esquecer de atualizar `tamanho` em alguma operação.
- Remover o **último** elemento restante e deixar a sentinela mal ligada (ela deve voltar a apontar para si).
- Ler `no->proximo` depois de `free(no)` (use uma variável temporária).
- Dar `free` nos itens quando `liberar == NULL`.
- Chamar `liberar` na sentinela (ela tem `item == NULL`; só os nós com item são liberados).

## 6. Como testar sua parte sozinha

Crie `tests/teste_lista.c` (pasta `tests/`, separada do código principal):

```c
#include <assert.h>
#include <stdio.h>
#include "lista.h"

int main(void) {
    Lista *l = lista_criar();
    int a = 1, b = 2, c = 3;
    assert(l != NULL && lista_vazia(l));
    lista_inserir_fim(l, &a); lista_inserir_fim(l, &b); lista_inserir_inicio(l, &c);
    assert(lista_tamanho(l) == 3);
    assert(lista_remover_inicio(l) == &c);
    assert(lista_remover_fim(l) == &b);
    assert(lista_remover_fim(l) == &a);
    assert(lista_remover_fim(l) == NULL);          /* vazia */
    assert(lista_inserir_fim(l, NULL) == STATUS_ERRO_PARAMETRO);
    lista_destruir(&l, NULL);
    assert(l == NULL);
    puts("lista ok");
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Iinclude lista/lista.c tests/teste_lista.c -o /tmp/teste_lista
valgrind --leak-check=full /tmp/teste_lista     # precisa dizer "All heap blocks were freed"
```

Casos extras: um elemento só (inserir e remover); inserir início/fim alternados; destruir com lista cheia usando `free` como `liberar` (itens vindos de `malloc`); destruir com `NULL`.

## 7. Passo 4: infraestrutura do repositório (também é sua)

Crie na raiz um `Makefile` (as linhas de comando começam com **TAB**, não com espaços):

```make
CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -g -Iinclude
SRC     = $(wildcard lista/*.c iterador/*.c pilha/*.c app/*.c)
OBJ     = $(SRC:.c=.o)
BIN     = agenda

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

valgrind: $(BIN)
	valgrind --leak-check=full --show-leak-kinds=all ./$(BIN)

clean:
	rm -f $(OBJ) $(BIN)

.PHONY: all valgrind clean
```

Se copiar e colar, confira que as linhas de comando continuam começando com TAB (não espaços). Crie também um `.gitignore` com `*.o`, `agenda` e `agenda.dat`.

**Atenção:** o `make` completo só funciona quando **todos** os módulos existirem (senão o *linker* reclama de funções faltando). Enquanto isso, cada pessoa compila a própria parte com `gcc -c` ou com o comando de teste da sua seção.

## 8. Pronto quando…

- [ ] `status.h` e `lista.h` commitados na reunião de definição; `lista_interno.h` combinado e commitado **cedo** (a Pessoa 2 precisa dele).
- [ ] As 10 funções de `lista.h` implementadas, sem `TODO`.
- [ ] Compila com `-Wall -Wextra` sem avisos.
- [ ] Teste acima passa e o Valgrind não aponta vazamento nem acesso inválido.
- [ ] Comentário Doxygen de `lista.h` bate com o que o código faz.
- [ ] `Makefile` e `.gitignore` criados.

## 9. Fluxo de trabalho

- Branch: `pessoa1-lista`. Commits pequenos e com mensagem clara (`lista: implementa inserir_fim`).
- Pull Request para a `main` quando a seção 8 estiver completa.
- **Quem revisa o seu código:** Pessoa 4. **Você revisa:** Pessoa 2.
