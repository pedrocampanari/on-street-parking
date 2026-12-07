# on-street-parking

Gerenciador de **estacionamento em uma via**, escrito em C. É o trabalho prático da disciplina **Estrutura de Dados II** (IFMS, Campus Três Lagoas) e aborda **tabelas hash** e **árvores rubro-negras**.

---

## O problema

Uma via tem **M metros** e, no início, uma única vaga livre do tamanho da via. Os veículos estacionam **em linha**, um atrás do outro. Cada veículo tem uma **identificação única** e ocupa **m metros**. O programa permite:

- **estacionar** um veículo: ele ocupa uma vaga livre que o comporte, e a sobra continua livre;
- **retirar** um veículo pela identificação: a vaga volta a ficar livre;
- colocar um veículo na **fila de espera** quando não há vaga compatível.

A cada operação o programa mostra o mapa da via, a ocupação, a árvore de vagas livres, a tabela hash e a fila.

---

## Estruturas de dados

| Estrutura | Implementação | Guarda |
|---|---|---|
| **Tabela hash** | encadeamento separado, `h(k) = k mod m`, `m` primo | todos os veículos (estacionados e na fila), indexados pelo `id` |
| **Árvore rubro-negra de vagas** | `available_parking_spaces` (`type 0`) | vagas livres, ordenadas por tamanho |
| **Árvore rubro-negra de trechos** | `sections_of_the_road` (`type 1`) | todos os trechos da via, livres e ocupados |
| **Lista encadeada** | `WaitingList` | fila de veículos aguardando vaga, em ordem de chegada |

A **árvore balanceada escolhida é a rubro-negra**: uma única implementação usada para as duas árvores.

---

## Estrutura do projeto

```
on-street-parking/
├── apps/
│   └── main.c                         # ponto de entrada e laço do menu
├── include/                           # headers públicos
│   ├── hash-table-lib.h
│   ├── linked-list-lib.h
│   ├── on-parking-street-lib.h
│   ├── red-black-tree-lib.h
│   └── structures-lib.h
├── src/
│   ├── hash-table-lib/                # tabela hash + lista encadeada
│   │   ├── hash-table-lib.c
│   │   ├── linked-list-lib.c
│   │   └── README.md
│   ├── red-black-tree-lib/            # árvore rubro-negra
│   │   ├── red-black-tree-lib.c
│   │   └── README.md
│   └── integration-lib/               # tipos do domínio + controle do programa
│       ├── on-parking-street-lib.c
│       ├── structures-lib.c
│       └── README.md
├── Makefile
└── README.md
```

Gerados na compilação (ignorados pelo git): `bin/`, `obj/` e `src/debug/`.

### Documentação de cada biblioteca

- [Tabela Hash + Lista Encadeada](src/hash-table-lib/README.md)
- [Árvore Rubro-Negra](src/red-black-tree-lib/README.md)
- [Integração de Estruturas e Controle](src/integration-lib/README.md)

---

## Requisitos

- `gcc`
- `make`
- `gdb` (opcional, para depuração)

O código compila sem avisos com `-Wall -Wextra -pedantic`.

---

## Como compilar e executar

```bash
make            # limpa, compila os objetos, o executável e a versão de depuração
make run        # executa ./bin/on-parking-street
```

### Alvos do Makefile

| Alvo | O que faz |
|---|---|
| `make` / `make all` | `clean` + `tads` + `exec` + `debug` |
| `make clean` | apaga e recria `bin/`, `obj/` e `src/debug/` |
| `make tads` | compila cada biblioteca para `obj/*.o` |
| `make exec` | liga `apps/main.c` aos objetos e gera `bin/on-parking-street` |
| `make debug` | compila tudo com `-g` e gera `src/debug/on-parking-street-debug` |
| `make run` | limpa a tela e executa o programa |
| `make run_debug` | abre a versão de depuração no `gdb` |

### Depuração

```bash
make debug
make run_debug
(gdb) run                 # executa interativamente
(gdb) run < entrada.txt   # executa lendo as entradas de um arquivo
(gdb) bt                  # mostra a pilha de chamadas após um erro
```

---

## Como usar

1. Informe o **comprimento M** da via, em metros.
2. Escolha uma operação no menu:

```
	OPERAÇÕES:
	1. Estacionamento de Veículo
	2. Saída de Veículo
	3. Encerrar programa
```

- **1. Estacionamento:** informe o `ID`, o tipo (1 carro, 2 SUV, 3 caminhão, 4 van, 5 caminhonete; 0 cancela) e o tamanho em metros.
- **2. Saída:** informe o `ID` e confirme com `1` (SIM) ou cancele com `0` (NÃO).
- **3. Encerrar:** libera a memória e sai.

### Exemplo de tela

Via de 20 m com os veículos 41 (4,50 m), 17 (5,20 m) e 88 (3,80 m), depois da saída do 17:

```
Via: 20.00 m	Ocupação: 41.50 %
[41 4.50][livre 5.20][88 3.80][livre 6.50]

ÁRVORE DE VAGAS LIVRES:
6.50 (B)
	5.20 (R)

===================================================
Load factor: 28.57 %
===================================================
0:
1:
2:
3:
4: 88
5:
6: 41
===================================================

FILA DE ESPERA:
```

- **Mapa:** `[id tamanho]` para trechos ocupados, `[livre tamanho]` para vagas livres, na ordem da via.
- **Árvore de vagas:** impressa "deitada" (raiz à esquerda), com `R` para nó vermelho e `B` para nó preto.
- **Hash:** cada linha é uma posição da tabela, com a lista de colisões.

---

## Notas

Declaração usada durante o desenvolvimento para evitar o erro do ISO C sobre unidade de tradução vazia:

```c
extern int make_iso_compilers_happy;
```

---

## Autor

Pedro Henrique Oliveira Campanari: Estrutura de Dados II, IFMS Campus Três Lagoas.
