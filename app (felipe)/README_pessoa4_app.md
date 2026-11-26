# Pessoa 4 — Aplicação (`app/`)

**Você vai criar:** o programa que o usuário vê: `main`, menu, comandos, mensagens, e a integração de tudo. Também cuida da **documentação final** do projeto.

| Arquivo | O que é |
|---|---|
| `include/app.h` | interface das funções da aplicação (reunião de definição) |
| `app/app.c` | implementação dos comandos e do menu |
| `app/main.c` | ponto de entrada |
| `README.md` (raiz), `Doxyfile` | documentação |

**Regra principal:** você usa **somente a API pública** (`include/`). Nunca inclua `lista_interno.h` nem acesse campos de `struct`. Para conferir: `grep -rn "lista_interno" app/` deve voltar vazio.

**Dependências:** você usa tudo (lista, iterador, tarefa, pilha, relógio, armazenamento). Enquanto os outros não entregam, **crie versões temporárias** (funções vazias que só devolvem `NULL`/`0`, num arquivo seu fora do repositório) para o seu código compilar, e escreva primeiro a parte de entrada/saída: menu, leitura de comandos, mensagens.

---

## 1. Passo 1: o header (na reunião de definição, com todos)

Leia `include/README.md` para o molde. A API que o grupo vai adotar:

```c
/* include/app.h  (inclui lista.h, pilha.h, tarefa.h, status.h, stddef.h) */
void   app_saudar(void);
void   app_mostrar_feito_ontem(const Pilha *feito);
void   app_mostrar_feito_hoje(const Pilha *feito);
void   app_imprimir_agenda(Lista *agenda);
Status app_adicionar(Lista *agenda, const char *titulo, Prioridade prioridade);
Status app_remover(Lista *agenda, size_t numero);                    /* numero: 1-based */
Status app_concluir(Lista *agenda, Pilha *feito, size_t numero);     /* numero: 1-based */
void   app_executar(Lista *agenda, Pilha *feito);                    /* laço do menu */
```

---

## 2. Passo 2: escreva `app/main.c`

A `main` só **orquestra**; quase nenhuma lógica. Ordem das ações:

1. Criar as duas estruturas: `Lista *agenda = lista_criar();` e `Pilha *feito = pilha_criar();`. Se alguma for `NULL`, avisar e ir para a limpeza.
2. `armazenamento_carregar("agenda.dat", agenda, feito)` (no primeiro uso o arquivo não existe: não é erro).
3. `app_saudar();` → `app_mostrar_feito_ontem(feito);` → `app_imprimir_agenda(agenda);`
4. `app_executar(agenda, feito);` (menu até o usuário sair).
5. `armazenamento_salvar("agenda.dat", agenda, feito)`. **Salvar vem ANTES de destruir** (senão salva estruturas já liberadas).
6. Limpeza: `lista_destruir(&agenda, tarefa_destruir);` e `pilha_destruir(&feito, tarefa_destruir);` (o segundo argumento libera também as tarefas que estiverem dentro).
7. Devolver `0` se tudo certo, `1` se houve erro.

Esqueleto para você completar:

```c
int main(void)
{
    int codigo = 0;
    Lista *agenda = lista_criar();
    Pilha *feito  = pilha_criar();

    if (agenda == NULL || feito == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria.\n");
        codigo = 1;
    } else {
        /* carregar -> saudar -> feito de ontem -> agenda -> menu -> salvar */
    }

    lista_destruir(&agenda, tarefa_destruir);   /* aceita NULL */
    pilha_destruir(&feito, tarefa_destruir);    /* aceita NULL */
    return codigo;
}
```

Use texto **sem acento** nos `printf` de erro (terminais que não são UTF-8 mostram lixo).

---

## 3. Passo 3: funções de `app/app.c`

Convenção: o usuário digita números a partir de **1** (1 = topo). Prioridades no menu: `1 = urgente`, `2 = médio`, `3 = tranquilo` (converta para o enum `Prioridade`: urgente = 0, médio = 1, tranquilo = 2).

### `app_saudar()`
`h = relogio_hora()`; `5 ≤ h < 12` → "Bom dia", `12 ≤ h < 18` → "Boa tarde", senão "Boa noite". Mensagem do backlog: *"Bom dia! Coloque as suas tarefas de hoje."*

### `app_mostrar_feito_ontem(feito)` e `app_mostrar_feito_hoje(feito)`
Crie uma função auxiliar `static void imprimir_feito_da_data(const Pilha *feito, int data)` e chame com `relogio_ontem()` / `relogio_hoje()`:
- `for (size_t i = 0; i < pilha_tamanho(feito); i++)`: `Tarefa *t = (Tarefa *) pilha_espiar(feito, i);`
- se `tarefa_data_conclusao(t) == data`, imprima `- [PRIORIDADE] título`.
- Se nada foi impresso: "Nenhuma tarefa concluída ontem/hoje."

### `app_imprimir_agenda(agenda)`
- Vazia (`lista_vazia`): "Agenda vazia."
- Senão: `Iterador *it = iterador_criar(agenda)`; enquanto válido, imprima algo como
  `" 1. [URGENTE] Entregar projeto"` usando `iterador_indice(it) + 1`, `tarefa_prioridade_nome(tarefa_prioridade(t))` e `tarefa_titulo(t)`; no fim `iterador_destruir(&it)`.
- Se `iterador_criar` devolver `NULL`, avise e saia.

### `app_adicionar(agenda, titulo, prioridade)`  (**a mais importante**: usa o iterador de verdade)
1. Valide o título: não vazio, sem `|`, tamanho máximo combinado com a Pessoa 3 (ex.: 200). Inválido → `STATUS_ERRO_PARAMETRO`.
2. `Tarefa *t = tarefa_criar(titulo, prioridade)`; `NULL` → `STATUS_ERRO_ALOCACAO`.
3. `Iterador *it = iterador_criar(agenda)` (se `NULL`, `tarefa_destruir(t)` e erro).
4. Avance **enquanto** o iterador for válido **e** `tarefa_prioridade(atual) <= prioridade` (ou seja, enquanto o atual é igual ou mais importante). Ao parar, você está no primeiro item **menos importante** que o novo (ou no fim da lista, inválido).
5. `Status s = iterador_inserir_antes(it, t);` (no fim da lista, o iterador inválido insere no fim: já funciona).
6. **Se `s != STATUS_OK`, `tarefa_destruir(t)`** (senão vaza). `iterador_destruir(&it)`; devolva `s`.

Resultado: urgentes primeiro, depois médias, depois tranquilas; dentro de cada grupo, por ordem de chegada.

### `app_remover(agenda, numero)`
1. `numero == 0` → `STATUS_ERRO_POSICAO`; `lista_vazia` → `STATUS_ERRO_VAZIA`.
2. Crie o iterador e avance `numero - 1` vezes (parando se ficar inválido).
3. Inválido → destrua o iterador e devolva `STATUS_ERRO_POSICAO`.
4. `Tarefa *t = iterador_remover(it); tarefa_destruir(t);` → `STATUS_OK`.

### `app_concluir(agenda, feito, numero)`
1. Mesmas validações de `app_remover`.
2. Tire a tarefa da agenda:
   - `numero == 1` → `lista_remover_inicio(agenda)` (a operação de extremidade, "retirar do topo");
   - senão → iterador, como em `app_remover` (**não destrua o iterador ainda**).
3. `Status s = pilha_empilhar(feito, t);`
4. **Só se `s == STATUS_OK`**, chame `tarefa_concluir(t, relogio_hoje())`. (Essa ordem evita deixar uma data de conclusão em uma tarefa que voltou para a agenda.)
5. **Se falhou**, devolva a tarefa **ao mesmo lugar**: no caso do topo, `lista_inserir_inicio`; no caso do iterador, `iterador_inserir_antes(it, t)` (o iterador está parado exatamente no elemento seguinte). Se nem isso der certo, `tarefa_destruir(t)` para não vazar.
6. Destrua o iterador (se foi criado) e devolva `s`.

### `app_executar(agenda, feito)`: o menu
```
1) Ver agenda          4) Concluir tarefa (1 = topo)
2) Adicionar tarefa    5) Ver feito de hoje
3) Remover tarefa      6) Ver feito de ontem
0) Sair
```
- **Leia sempre com `fgets`** (+ `strtol` para números). Evite `scanf`: ele deixa o `\n` no buffer e quebra a leitura do título logo em seguida. Remova o `\n` do fim do título lido.
- Se `fgets` devolver `NULL` (Ctrl+D / fim da entrada), **saia do laço** (assim o programa ainda salva).
- Crie uma função auxiliar `static void mostrar_resultado(Status s)` que traduz cada `Status` em uma mensagem amigável ("Tarefa adicionada!", "Numero invalido.", "A agenda esta vazia.", "Sem memoria.").
- Opção inválida: avise e mostre o menu de novo.

---

## 4. Teste de ponta a ponta (quando todos entregarem)

1. Apague `agenda.dat`. Rode `./agenda`: deve dar boas-vindas e "Agenda vazia".
2. Adicione: "Tranquila A" (3), "Urgente B" (1), "Média C" (2), "Urgente D" (1). A ordem impressa deve ser **Urgente B, Urgente D, Média C, Tranquila A**.
3. Conclua o **1** (topo): "Urgente B" some da agenda e aparece no "feito de hoje".
4. Tente remover um número que não existe, o `0` e texto no lugar de número: mensagem de erro, sem quebrar.
5. Saia (`0`), rode de novo: a agenda e o feito de hoje **continuam**.
6. **Testar "ontem" sem esperar um dia:** abra `agenda.dat`, troque a data de uma linha `F|...` para a data de ontem (formato `AAAAMMDD`), rode de novo: a tarefa deve aparecer na mensagem inicial "feito ontem".
7. `valgrind --leak-check=full ./agenda` percorrendo esses passos: **0 bytes perdidos**.

## 5. Documentação e entrega (também é sua)

- [ ] **README da raiz**: descrição do projeto, integrantes (nomes completos), como compilar/executar (`make`, `./agenda`), como usar o menu.
- [ ] **Doxygen**: `Doxyfile` configurado (veja `include/README.md`) e documentação gerada.
- [ ] **Histórico no GitHub**: confira que cada pessoa tem commits próprios.
- [ ] Revisão final: nenhum `TODO` restante (`grep -rn TODO lista iterador pilha app`).

## 6. Pronto quando…

- [ ] `app.h` commitado na reunião de definição.
- [ ] As 8 funções de `app.h` e a `main` implementadas, sem `TODO`.
- [ ] Teste de ponta a ponta (seção 4) passou, com Valgrind limpo.
- [ ] `grep -rn "lista_interno" app/` vazio.
- [ ] Documentação da seção 5 completa.

## 7. Fluxo de trabalho

- Branch: `pessoa4-app`. Você é a **integradora**: quando alguém entregar um módulo, atualize a `main` local e teste com ele.
- **Quem revisa o seu código:** Pessoa 3. **Você revisa:** Pessoa 1.
