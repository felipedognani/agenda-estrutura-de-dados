# `include/` — Interfaces públicas (contratos)

Esta pasta vai guardar **só os arquivos `.h`** do projeto. Eles são o **contrato** entre as pessoas do grupo:
quem implementa um módulo promete cumprir o que está escrito no header; quem usa o módulo só pode contar com isso.

> **Regra de ouro:** não mude um `.h` sozinho. Mudou assinatura, parâmetro, retorno ou comportamento?
> Avise o grupo **antes**, combinem, e só então altere (veja a seção 6).

---

## 1. Passo zero: a reunião de definição (todos juntos, 30–60 min)

Antes de qualquer pessoa programar, o grupo escreve **todos os `.h`** juntos e faz um commit na `main`.
Com os headers fechados, as quatro pessoas trabalham em paralelo sem esperar umas pelas outras.

Os headers a escrever (cada pessoa tem a lista exata de funções no README da própria pasta):

| Header | O que define | Dono (implementa o `.c`) | Quem usa |
|---|---|---|---|
| `status.h` | `enum Status` (códigos de retorno) | Pessoa 1 | todos |
| `lista.h` | TAD `Lista` (dupla, circular, sentinela) | Pessoa 1 | Pessoas 2, 3 e 4 |
| `iterador.h` | TAD `Iterador` (percorrer e inserir/remover no meio da lista) | Pessoa 2 | Pessoas 3 e 4 |
| `tarefa.h` | TAD `Tarefa` + `enum Prioridade` | Pessoa 2 | Pessoas 3 e 4 |
| `pilha.h` | TAD `Pilha` (array dinâmico) | Pessoa 3 | Pessoas 3 e 4 |
| `relogio.h` | Data/hora local (utilitário) | Pessoa 3 | Pessoa 4 |
| `armazenamento.h` | Salvar/carregar em arquivo | Pessoa 3 | Pessoa 4 (`main`) |
| `app.h` | Funções da aplicação (menu e comandos) | Pessoa 4 | `main.c` |

Quem depende de quem (seta = "usa"):

```
app  ─►  lista, iterador, pilha, tarefa, relogio, armazenamento
armazenamento ─► lista, iterador, pilha, tarefa
iterador ─► lista   (e, por dentro, lista/lista_interno.h — privado)
tarefa, pilha, relogio ─► (ninguém)
```

## 2. Como se escreve um header (modelo)

Todo `.h` do projeto segue este molde. Exemplo com um pedaço da lista:

```c
#ifndef LISTA_H            /* include guard: evita incluir o mesmo header 2 vezes */
#define LISTA_H

#include <stdbool.h>       /* para bool */
#include <stddef.h>        /* para size_t */
#include "status.h"        /* para Status */

/** @file lista.h
 *  @brief TAD Lista: duplamente encadeada, circular, com nó sentinela. */

typedef struct lista Lista;   /* tipo OPACO: a struct só existe dentro de lista.c */

/**
 * @brief Insere um item no fim da lista.
 * @param l    lista (não pode ser NULL)
 * @param item ponteiro a guardar (não pode ser NULL)
 * @return STATUS_OK, STATUS_ERRO_PARAMETRO ou STATUS_ERRO_ALOCACAO
 */
Status lista_inserir_fim(Lista *l, void *item);

#endif
```

Ingredientes de todo header:
1. **Include guard** (`#ifndef / #define / #endif`).
2. Só **declarações**: `typedef`, `enum`, protótipos. Nada de código de função.
3. **Tipo opaco** nos TADs (`typedef struct lista Lista;` sem definir a struct).
4. Um **comentário Doxygen por função** (`@brief`, `@param`, `@return`). Esse comentário **é a especificação**: define o que acontece em cada caso de erro.

## 3. Convenções que valem para TODOS os módulos

**Itens genéricos.** `Lista` e `Pilha` guardam `void *`. Quem usa converte de volta:
`Tarefa *t = (Tarefa *) lista_remover_inicio(agenda);`

**`NULL` nunca é um item válido.** Inserir `NULL` devolve `STATUS_ERRO_PARAMETRO`. Por isso `NULL` pode ser o retorno de "estrutura vazia" nas remoções e consultas.

**Retornos:**

| Situação | Como a função avisa |
|---|---|
| Função que **insere/altera** | devolve `Status` |
| Função que **remove/consulta** um item | devolve o item; `NULL` = vazia/inválido |
| Função `criar` | devolve o ponteiro; `NULL` = falha de alocação |
| Função de pergunta (`vazia`, `valido`, `concluida`) | devolve `bool` |

**`Status` (em `status.h`):**

| Valor | Quando usar |
|---|---|
| `STATUS_OK` | deu certo |
| `STATUS_ERRO_ALOCACAO` | `malloc`/`realloc` falhou (a estrutura deve continuar **intacta**) |
| `STATUS_ERRO_PARAMETRO` | ponteiro `NULL`, item `NULL`, valor inválido |
| `STATUS_ERRO_VAZIA` | operação inválida porque está vazia |
| `STATUS_ERRO_POSICAO` | número/posição que não existe |

**Destruição.** `xxx_destruir(&x, liberar)`:
- recebe o **endereço** do ponteiro e põe `*x = NULL` no final (evita ponteiro solto);
- `liberar` é a função que libera cada item (use `tarefa_destruir`); `NULL` = não libera os itens;
- **deve aceitar** `x == NULL` e `*x == NULL` sem quebrar.

**`tarefa_destruir(void *t)`** recebe `void *` de propósito: assim serve de callback para `lista_destruir` e `pilha_destruir`.

**Posições:** dentro das estruturas (`iterador_indice`, `pilha_espiar`) a contagem começa em **0**; para o usuário (menu, `app_remover`, `app_concluir`) começa em **1** (1 = topo da agenda).

**Datas** são inteiros `AAAAMMDD` (ex.: `20261126`). `0` significa "sem data / pendente".

**`const`.** `const Lista *` significa "esta função só lê". Exceção: `armazenamento_salvar` e `app_imprimir_agenda` recebem `Lista *` (sem `const`) porque criam um `Iterador`, que precisa de `Lista *`; eles **não modificam** a lista.

## 4. Regras de uso dos headers

1. Um módulo inclui **apenas** os headers de que precisa (`#include "lista.h"`). O `Makefile` deve compilar com `-Iinclude`.
2. **Ninguém inclui `lista/lista_interno.h`**, exceto `lista.c` (Pessoa 1) e `iterador.c` (Pessoa 2). Para conferir: `grep -rn "lista_interno" app/ pilha/` deve voltar vazio.
3. Não coloque **código** em header.
4. Se a sua implementação faz diferente do comentário do header, ou o código está errado, ou o comentário precisa mudar (com acordo do grupo).

## 5. Gerar a documentação (bônus)

Com Doxygen instalado (`sudo apt install doxygen graphviz`), na raiz do repositório:

```bash
doxygen -g Doxyfile     # só na primeira vez; ajuste INPUT = include lista iterador pilha app
doxygen Doxyfile
```

Responsável: Pessoa 4. Quanto melhores os comentários dos `.h`, melhor a documentação gerada.

## 6. Como mudar um header depois de combinado

1. Descreva no grupo o que muda e por quê.
2. Veja quem usa (tabela da seção 1): essas pessoas precisam concordar.
3. Faça a mudança em uma **branch** (`header-mudanca-xyz`) e abra Pull Request marcando **todas** as pessoas afetadas.
4. Só faça *merge* depois de a dona do `.c` e quem usa a função aprovarem.
5. Atualize o comentário Doxygen e, se for convenção geral, este README.
