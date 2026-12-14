# Pessoa 2 — Iterador e Tarefa (`iterador/`)

**Você vai criar:** o TAD `Iterador` (percorrer a lista e inserir/remover no meio) e o TAD `Tarefa`.

| Arquivo | O que é |
|---|---|
| `include/tarefa.h` | interface da tarefa e `enum Prioridade` (reunião de definição) |
| `include/iterador.h` | interface do iterador (reunião de definição) |
| `iterador/tarefa.c` | implementação da tarefa |
| `iterador/iterador.c` | implementação do iterador |

**Dependências:** o iterador usa a lista (Pessoa 1). Você pode **escrever** o código logo, mas só consegue **testar** quando `lista.c` estiver pronta. A `Tarefa` não depende de ninguém: **comece por ela**.
**Quem depende de você:** Pessoa 3 (`armazenamento` cria tarefas e percorre a agenda) e Pessoa 4 (usa o iterador para quase tudo). Entregue `tarefa.c` primeiro.

---

## 1. Passo 1: os headers (na reunião de definição, com todos)

Leia `include/README.md` para o molde. A API que o grupo vai adotar:

```c
/* include/tarefa.h */
typedef enum {
    PRIORIDADE_URGENTE   = 0,
    PRIORIDADE_MEDIO     = 1,
    PRIORIDADE_TRANQUILO = 2
} Prioridade;            /* menor número = mais importante = mais perto do topo */

typedef struct tarefa Tarefa;

Tarefa     *tarefa_criar(const char *titulo, Prioridade prioridade);
void        tarefa_destruir(void *t);            /* void* para servir de callback */
const char *tarefa_titulo(const Tarefa *t);
Prioridade  tarefa_prioridade(const Tarefa *t);
const char *tarefa_prioridade_nome(Prioridade p);
void        tarefa_concluir(Tarefa *t, int data);   /* data = AAAAMMDD */
bool        tarefa_concluida(const Tarefa *t);
int         tarefa_data_conclusao(const Tarefa *t); /* 0 se pendente */

/* include/iterador.h */
typedef struct iterador Iterador;

Iterador *iterador_criar(Lista *l);              /* no 1º elemento */
void      iterador_destruir(Iterador **it);
void      iterador_reiniciar(Iterador *it);
bool      iterador_valido(const Iterador *it);   /* false = parado na sentinela */
void     *iterador_obter(const Iterador *it);
size_t    iterador_indice(const Iterador *it);   /* 0-based */
void      iterador_proximo(Iterador *it);
void      iterador_anterior(Iterador *it);
Status    iterador_inserir_antes(Iterador *it, void *item);
void     *iterador_remover(Iterador *it);        /* remove o atual e avança */
```

`iterador.h` inclui `"lista.h"` e `"status.h"`.

---

## 2. PARTE A — Tarefa (`iterador/tarefa.c`)

Defina a struct **dentro do `.c`** (tipo opaco):

```c
struct tarefa {
    char *titulo;          /* cópia própria do título (malloc) */
    Prioridade prioridade;
    int data_conclusao;    /* AAAAMMDD; 0 = pendente */
};
```

> ⚠️ **Não use `strdup`.** O projeto compila com `-std=c11`, onde `strdup` não é declarada. Faça `malloc(strlen(titulo) + 1)` e `memcpy`/`strcpy`.

| Função | O que fazer |
|---|---|
| `tarefa_criar(titulo, prioridade)` | Devolva `NULL` se `titulo` for `NULL`, vazio (`titulo[0] == '\0'`) ou se `prioridade` não for 0, 1 ou 2. `malloc` da struct; `malloc` + cópia do título; se a **segunda** alocação falhar, `free` da struct. `data_conclusao = 0`. |
| `tarefa_destruir(void *t)` | Converta: `Tarefa *x = (Tarefa *) t;`. Aceite `NULL`. `free(x->titulo)` e depois `free(x)`. |
| `tarefa_titulo(t)` | Devolve `t->titulo` (ou `NULL` se `t == NULL`). Não copie: quem recebe só lê. |
| `tarefa_prioridade(t)` | Devolve `t->prioridade` (se `t == NULL`, devolva `PRIORIDADE_TRANQUILO`). |
| `tarefa_prioridade_nome(p)` | `switch`: `"URGENTE"`, `"MEDIO"`, `"TRANQUILO"`; outro valor → `"?"`. |
| `tarefa_concluir(t, data)` | Se `t != NULL` e `data > 0`, `t->data_conclusao = data`. |
| `tarefa_concluida(t)` | `t != NULL && t->data_conclusao != 0`. |
| `tarefa_data_conclusao(t)` | `t->data_conclusao` (0 se `t == NULL`). |

---

## 3. PARTE B — Iterador (`iterador/iterador.c`)

### Ideia central
O iterador é um "dedo" apontando para um nó da lista. Como a lista é circular com sentinela:

```
        [S] ◄──► [A] ◄──► [B] ◄──► [C] ◄──► (volta para S)
                  ▲
               iterador (atual = A, indice = 0)
```

- **Válido** = `atual != lista->sentinela`. Parado na sentinela = "acabou a lista" (inválido).
- Percurso típico (é assim que as Pessoas 3 e 4 vão usar):
  ```c
  Iterador *it = iterador_criar(lista);
  while (iterador_valido(it)) {
      Tarefa *t = (Tarefa *) iterador_obter(it);
      /* ... usa t ... */
      iterador_proximo(it);
  }
  iterador_destruir(&it);
  ```
- Seu `iterador.c` inclui `"../lista/lista_interno.h"` (o header privado combinado com a Pessoa 1) e define a struct:
  ```c
  struct iterador {
      Lista *lista;
      No *atual;        /* == lista->sentinela quando o iterador é inválido */
      size_t indice;    /* posição 0-based do atual (== tamanho quando inválido) */
  };
  ```
- **Invariante a manter sempre:** `indice` é a posição 0-based do `atual`; quando inválido, `indice == lista->tamanho`.

### Funções

| Função | O que fazer |
|---|---|
| `iterador_criar(l)` | `l == NULL` → `NULL`. `malloc`; `lista = l`; `atual = l->sentinela->proximo`; `indice = 0`. (Lista vazia: `atual` já é a sentinela, ou seja, inválido, com `indice == 0 == tamanho`. Está certo.) |
| `iterador_destruir(&it)` | Aceita `NULL`. `free(*it)`, `*it = NULL`. **Não mexe na lista.** |
| `iterador_reiniciar(it)` | `atual = sentinela->proximo`; `indice = 0`. |
| `iterador_valido(it)` | `it != NULL && it->atual != it->lista->sentinela`. |
| `iterador_obter(it)` | Válido → `it->atual->item`; senão `NULL`. |
| `iterador_indice(it)` | `it->indice` (0 se `it == NULL`). |
| `iterador_proximo(it)` | **Sugestão:** se inválido, não faz nada. Se válido: `atual = atual->proximo; indice++`. (Chegando ao fim, `atual` vira a sentinela e `indice` vira `tamanho`: consistente com a invariante.) |
| `iterador_anterior(it)` | **Sugestão:** se inválido, não faz nada. Se válido: `atual = atual->anterior`; se virou a sentinela, `indice = tamanho`; senão `indice--`. |
| `iterador_inserir_antes(it, item)` | `it`/`item` `NULL` → `STATUS_ERRO_PARAMETRO`. Cria o nó **entre `atual->anterior` e `atual`** (se `atual` é a sentinela, isso é o **fim** da lista: funciona sem caso especial). `tamanho++` e **`indice++`** (válido: o atual foi empurrado uma posição; inválido: o novo `tamanho` cresceu). `malloc` falhou → `STATUS_ERRO_ALOCACAO` sem alterar nada. |
| `iterador_remover(it)` | Inválido → `NULL`. Guarde `prox = atual->proximo` e o `item`; religue os vizinhos; `free(atual)`; `tamanho--`; `atual = prox`. **`indice` não muda** (o seguinte ocupa a mesma posição; se era o último, `indice` continua igual ao novo `tamanho`). Devolve o item. |

> As decisões marcadas "**Sugestão**" (comportamento de `proximo`/`anterior` quando inválido) precisam ser **combinadas com o grupo e escritas no comentário de `iterador.h`**, para a Pessoa 4 saber.

### Reaproveite o código da Pessoa 1
Se ela criar `lista_interno_inserir_antes(l, pos, item)` e `lista_interno_remover_no(l, no)` (veja o README dela), então `iterador_inserir_antes` e `iterador_remover` viram "chama a função + ajusta `indice`". Evita duplicar a religação de ponteiros e o risco de esquecer o `tamanho`.

### ⚠️ Cuidado importante
Se **dois** iteradores existem na mesma lista e um deles remove o nó onde o outro está parado, o segundo fica com ponteiro solto. Regra do projeto: **modifique a lista com um iterador por vez** e, depois de remover/inserir, não reaproveite outros iteradores antigos. Escreva isso no comentário de `iterador.h`.

---

## 4. Como testar sua parte sozinha

**Tarefa** (não precisa da lista): criar com título válido/vazio/`NULL`; conferir os getters; `tarefa_concluir` muda `tarefa_concluida`; `tarefa_destruir(NULL)` não quebra; Valgrind sem vazamento.

**Iterador** (precisa da `lista.c` pronta). Cenários, usando `int`s como itens:
1. Lista vazia: `iterador_criar` → `iterador_valido` é `false`.
2. Percorrer 3 itens: ordem certa, `iterador_indice` = 0, 1, 2, e termina inválido com índice 3.
3. `inserir_antes` no primeiro, no meio e com iterador inválido (vai para o fim): confira ordem e `lista_tamanho`.
4. `remover` no primeiro, no meio, no último e o **único** elemento; confira o item devolvido e que o iterador aponta para o seguinte.
5. `iterador_reiniciar` depois de mexer na lista.
6. Valgrind: sem vazamento (destrua o iterador **e** a lista).

```bash
gcc -std=c11 -Wall -Wextra -Iinclude lista/lista.c iterador/iterador.c tests/teste_iterador.c -o /tmp/teste_it
valgrind --leak-check=full /tmp/teste_it
```

## 5. Pronto quando…

- [ ] `tarefa.h` e `iterador.h` commitados na reunião de definição.
- [ ] 8 funções de `tarefa.h` e 10 de `iterador.h` implementadas, sem `TODO`.
- [ ] Compila com `-Wall -Wextra` sem avisos (sem `strdup`!).
- [ ] Cenários acima passam; Valgrind limpo.
- [ ] Comentários de `iterador.h` atualizados com as decisões combinadas.
- [ ] `tarefa.c` commitado cedo para as Pessoas 3 e 4 usarem.

## 6. Fluxo de trabalho

- Branch: `pessoa2-iterador`. Entregue **primeiro a Tarefa** (PR separado, se quiser).
- **Quem revisa o seu código:** Pessoa 1. **Você revisa:** Pessoa 3.
