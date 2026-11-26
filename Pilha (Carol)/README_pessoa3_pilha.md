# Pessoa 3 — Pilha, Relógio e Armazenamento (`pilha/`)

**Você vai criar:** o TAD `Pilha` (array dinâmico), o utilitário de data/hora e a persistência em arquivo.

| Arquivo | O que é |
|---|---|
| `include/pilha.h`, `include/relogio.h`, `include/armazenamento.h` | interfaces (reunião de definição) |
| `pilha/pilha.c` | a pilha |
| `pilha/relogio.c` | data e hora |
| `pilha/armazenamento.c` | salvar/carregar em arquivo |

**Ordem sugerida:** (1) `pilha.c` e (2) `relogio.c` não dependem de ninguém: comece por eles. (3) `armazenamento.c` depende da lista (P1), do iterador e da tarefa (P2): deixe por último.

---

## 1. Passo 1: os headers (na reunião de definição, com todos)

Leia `include/README.md` para o molde. A API que o grupo vai adotar:

```c
/* include/pilha.h */
typedef struct pilha Pilha;

Pilha *pilha_criar(void);
void   pilha_destruir(Pilha **p, void (*liberar)(void *));
Status pilha_empilhar(Pilha *p, void *item);
void  *pilha_desempilhar(Pilha *p);            /* NULL se vazia */
void  *pilha_topo(const Pilha *p);             /* NULL se vazia */
void  *pilha_espiar(const Pilha *p, size_t i); /* i = 0 é o topo; NULL se i >= tamanho */
size_t pilha_tamanho(const Pilha *p);
bool   pilha_vazia(const Pilha *p);

/* include/relogio.h */
int relogio_hoje(void);    /* AAAAMMDD */
int relogio_ontem(void);   /* AAAAMMDD */
int relogio_hora(void);    /* 0 a 23 */

/* include/armazenamento.h */
Status armazenamento_carregar(const char *caminho, Lista *agenda, Pilha *feito);
Status armazenamento_salvar(const char *caminho, Lista *agenda, const Pilha *feito);
```

`pilha.h` inclui `<stdbool.h>`, `<stddef.h>` e `"status.h"`; `armazenamento.h` inclui `"lista.h"`, `"pilha.h"` e `"status.h"`.
Escreva no comentário de `armazenamento.h` o **formato do arquivo** (seção 4) e que `carregar` com arquivo inexistente devolve `STATUS_OK` sem alterar nada.

---

## 2. PARTE A — Pilha (`pilha/pilha.c`)

### Para que serve no projeto
Guarda as tarefas **concluídas**: a mais recente fica no topo. A pilha cresce sozinha.

### A struct (dentro do `.c`)
```c
struct pilha {
    void **itens;       /* vetor de ponteiros, alocado com malloc/realloc */
    size_t tamanho;
    size_t capacidade;
};
```
`itens[0]` é o fundo e `itens[tamanho-1]` é o topo.

| Função | O que fazer |
|---|---|
| `pilha_criar()` | `malloc` da struct; `capacidade = 8` (ou outro valor inicial); `malloc(capacidade * sizeof(void *))` para `itens`; `tamanho = 0`. Se a 2ª alocação falhar, `free` da struct e devolva `NULL`. |
| `pilha_empilhar(p, item)` | `p`/`item` `NULL` → `STATUS_ERRO_PARAMETRO`. Se `tamanho == capacidade`: `void **novo = realloc(p->itens, 2 * p->capacidade * sizeof(void *));` **se `novo == NULL`, devolva `STATUS_ERRO_ALOCACAO` e mantenha `p->itens` como estava** (nunca faça `p->itens = realloc(p->itens, ...)` direto: perde o vetor antigo se falhar). Senão `p->itens = novo; capacidade *= 2`. Depois `p->itens[p->tamanho++] = item`. |
| `pilha_desempilhar(p)` | Vazia/`NULL` → `NULL`. Senão `return p->itens[--p->tamanho]`. |
| `pilha_topo(p)` | Vazia/`NULL` → `NULL`. Senão `p->itens[p->tamanho - 1]`. |
| `pilha_espiar(p, i)` | `i = 0` é o **topo**. `i >= tamanho` ou `p == NULL` → `NULL`. Senão `p->itens[p->tamanho - 1 - i]`. |
| `pilha_tamanho(p)` / `pilha_vazia(p)` | `0` / `true` se `p == NULL`. |
| `pilha_destruir(&p, liberar)` | Aceite `p == NULL` e `*p == NULL`. Se `liberar != NULL`, chame `liberar(itens[i])` para cada item restante. `free(itens)`, `free(*p)`, `*p = NULL`. |

**Por que `pilha_espiar` existe?** Uma pilha "pura" só deixa ver o topo. Mas as Pessoas 3 e 4 precisam **imprimir e salvar** o "feito" sem desempilhar (senão perderiam os dados). `pilha_espiar` é um acesso somente-leitura, justificado por essa necessidade.

---

## 3. PARTE B — Relógio (`pilha/relogio.c`)

Inclua `<time.h>`. Função auxiliar (`static`) sugerida: `static int formatar(const struct tm *tm)` → `(tm->tm_year + 1900) * 10000 + (tm->tm_mon + 1) * 100 + tm->tm_mday`.

| Função | O que fazer |
|---|---|
| `relogio_hoje()` | `time_t agora = time(NULL); struct tm tm = *localtime(&agora);` e devolva `formatar(&tm)`. (Copie o `struct tm`: `localtime` devolve ponteiro para área estática.) |
| `relogio_ontem()` | Igual a `hoje`, mas antes: `tm.tm_mday -= 1; tm.tm_hour = 12; tm.tm_isdst = -1; mktime(&tm);`. O `mktime` **normaliza** a data (1º de março → 28/fev, 1º de janeiro → 31/dez do ano anterior). Depois `formatar(&tm)`. |
| `relogio_hora()` | `tm.tm_hour` (0 a 23). |

Teste: imprima `hoje`, `ontem` e `hora` e confira com o sistema. Teste a virada de mês: numa cópia do `struct tm` com `tm_mday = 1`, aplique a mesma lógica e veja se dá o último dia do mês anterior.

---

## 4. PARTE C — Armazenamento (`pilha/armazenamento.c`)

Inclua `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<errno.h>`, `"armazenamento.h"`, `"iterador.h"` e `"tarefa.h"`.

### Formato do arquivo (uma tarefa por linha)

```
A|0|Entregar projeto de ED
A|1|Estudar grafos
F|2|20261125|Ler capítulo 3
F|0|20261126|Enviar relatório
```

- `A|prioridade|titulo` → **pendente** (agenda), na ordem em que aparece na agenda.
- `F|prioridade|AAAAMMDD|titulo` → **feita**, da **mais antiga para a mais recente** (assim, ao carregar e empilhar nessa ordem, a mais recente termina no topo).
- A prioridade é o número do enum (`0` urgente, `1` médio, `2` tranquilo).

### `armazenamento_salvar(caminho, agenda, feito)`
1. `fopen(caminho, "w")`; se falhar, devolva erro.
2. **Agenda:** `Iterador *it = iterador_criar(agenda)`; enquanto válido, `fprintf(f, "A|%d|%s\n", (int) tarefa_prioridade(t), tarefa_titulo(t))`; `iterador_destruir(&it)`.
3. **Feito**, do **fundo para o topo**: `for (size_t i = pilha_tamanho(feito); i > 0; i--)` use `pilha_espiar(feito, i - 1)` e escreva `F|prio|data|titulo`.
4. `fclose(f)`. **Não altere** `agenda` nem `feito`.
5. *(Melhoria)* escreva em `caminho.tmp` e use `rename(...)` no final: se o programa falhar no meio, o arquivo antigo não é corrompido.

### `armazenamento_carregar(caminho, agenda, feito)`
1. `fopen(caminho, "r")`. Se for `NULL` e o arquivo não existir (`errno == ENOENT`), é o **primeiro uso**: devolva `STATUS_OK` sem fazer nada.
2. Leia com `fgets(linha, sizeof linha, f)` (buffer de uns 512). Tire o `\n` (e `\r`, se houver) do fim.
3. Interprete **à mão** (os títulos têm espaços, então `sscanf("%s")` não serve):
   - `linha[0]` é `'A'` ou `'F'` e `linha[1] == '|'`; senão **ignore a linha** e continue.
   - Prioridade: `long p = strtol(linha + 2, &fim, 10);` e confira `*fim == '|'` e `0 <= p <= 2`.
   - Se for `F`: leia a data do mesmo jeito (`strtol`) e confira o próximo `'|'`.
   - O que sobra depois do último `'|'` é o **título**.
4. `Tarefa *t = tarefa_criar(titulo, (Prioridade) p);` (se der `NULL`, ignore a linha).
   - `A`: `lista_inserir_fim(agenda, t)`.
   - `F`: `tarefa_concluir(t, data); pilha_empilhar(feito, t)`.
5. **Se a inserção/empilhamento falhar**, chame `tarefa_destruir(t)` (senão vaza) e devolva `STATUS_ERRO_ALOCACAO`.
6. `fclose(f)` e `STATUS_OK`.

### Pontos a combinar com o grupo
- **Erro de arquivo:** não existe um `Status` específico. Sugestão: pedir à Pessoa 1 para acrescentar `STATUS_ERRO_ARQUIVO` em `status.h` (avisando todos, conforme `include/README.md`). Até lá, use `STATUS_ERRO_PARAMETRO`.
- **O caractere `|` no título quebra o formato.** Combine com a Pessoa 4 que `app_adicionar` **rejeita ou troca** `|` e limita o tamanho do título (ex.: 200 caracteres, menor que o seu buffer).

---

## 5. Como testar sua parte sozinha

**Pilha:** criar/vazia; empilhar mais de 8 itens (força o `realloc`); `desempilhar` devolve na ordem inversa; `espiar(0)` é o topo e `espiar(tamanho)` é `NULL`; desempilhar de vazia é `NULL`; destruir com `free` como `liberar`. Valgrind limpo.

**Armazenamento** (quando P1 e P2 entregarem): salvar e carregar de novo (**ida e volta**): a agenda sai na mesma ordem e o feito mantém o mesmo topo; arquivo inexistente → `STATUS_OK`; arquivo com linhas inválidas é ignorado; título com espaços e acentos. Abra o arquivo no editor e confira o formato.

```bash
gcc -std=c11 -Wall -Wextra -Iinclude pilha/pilha.c tests/teste_pilha.c -o /tmp/teste_pilha
valgrind --leak-check=full /tmp/teste_pilha
```

## 6. Pronto quando…

- [ ] Headers commitados na reunião de definição.
- [ ] 8 funções de `pilha.h`, 3 de `relogio.h` e 2 de `armazenamento.h` implementadas, sem `TODO`.
- [ ] Sem avisos com `-Wall -Wextra`; Valgrind limpo (inclusive nos caminhos de erro).
- [ ] Teste de ida e volta do armazenamento passa.
- [ ] Decisões (`|` no título, erro de arquivo) combinadas e registradas nos `.h`.

## 7. Fluxo de trabalho

- Branch: `pessoa3-pilha`. Entregue `pilha.c` e `relogio.c` primeiro (a Pessoa 4 usa os dois).
- **Quem revisa o seu código:** Pessoa 2. **Você revisa:** Pessoa 4.
