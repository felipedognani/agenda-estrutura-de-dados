# Agenda de Tarefas — Projeto Prático de Estruturas de Dados

Aplicação em linha de comando (CLI) desenvolvida em **C (padrão C11)** para organização de tarefas diárias com controle de prioridades, histórico de conclusão por data e persistência automática em arquivo texto (`agenda.dat`).

O projeto aplica os conceitos de **Tipos Abstratos de Dados (TADs)**, encapsulamento por tipos opacos, separação estrita entre interface (`.h`) e implementação (`.c`), tratamento de erros e gerenciamento seguro de memória dinâmica.

---

## Integrantes do Grupo

- **Felipe Boletti Dognani** — RA: `856600`
- **Ana Julia da Rocha Coelho** — RA: `856619`
- **Anny Satie Aguiar Uno** — RA: `856588`
- **Carolina Mesquita Lacerda** — RA: `859619`

---

## Estrutura do Projeto

```text
agenda-estrutura-de-dados/
├── include/               # Interfaces públicas (headers com documentação Doxygen)
│   ├── app.h              # Lógica de comandos, ordenação e menu interativo
│   ├── armazenamento.h    # Persistência em arquivo texto (agenda.dat)
│   ├── iterador.h         # TAD Iterador para percurso e modificação na Lista
│   ├── lista.h            # TAD Lista duplamente encadeada circular com sentinela
│   ├── pilha.h            # TAD Pilha dinâmica sequencial
│   ├── relogio.h          # Utilitário de data (AAAAMMDD) e hora local
│   ├── status.h           # Códigos padronizados de retorno (enum Status)
│   └── tarefa.h           # TAD Tarefa (título, prioridade e data de conclusão)
├── lista/
│   ├── lista.c            # Implementação da Lista
│   └── lista_interno.h    # Cabeçalho privado (acessado apenas por lista.c e iterador.c)
├── iterador/
│   ├── iterador.c         # Implementação do Iterador
│   └── tarefa.c           # Implementação da Tarefa
├── pilha/
│   ├── pilha.c            # Implementação da Pilha
│   ├── relogio.c          # Implementação das funções de data/hora
│   └── armazenamento.c    # Implementação da leitura e gravação de agenda.dat
├── app/
│   ├── app.c              # Implementação das regras da aplicação e interface CLI
│   └── main.c             # Ponto de entrada, inicialização e liberação dos recursos
└── testes/
    ├── teste_lista.c      # Testes unitários das operações da Lista
    └── teste_memoria.c    # Contabilização de alocações e liberações de memória
```
