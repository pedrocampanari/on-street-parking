# on-street-parking

Gerenciador de **estacionamento em uma via**, escrito em C. É o trabalho prático da disciplina **Estrutura de Dados II** (IFMS, Campus Três Lagoas) e aborda **tabelas hash** e **árvores rubro-negras**.

---

## O problema

Uma via tem **M metros** e, no início, uma única vaga livre do tamanho da via. Os veículos estacionam **em linha**, um atrás do outro. Cada veículo tem uma **identificação única** e ocupa **m metros**. O programa permite:

- **estacionar** um veículo no início da **menor vaga que o comporte**; a sobra continua livre;
- **retirar** um veículo pela identificação; a vaga liberada é **mesclada** com as vagas vizinhas livres, formando uma vaga só;
- colocar um veículo na **fila de espera** quando não há vaga compatível; sempre que uma saída abre espaço para o veículo que espera há mais tempo, o programa **pergunta** se ele deve estacionar.

A cada operação o programa mostra o mapa da via, a ocupação, a árvore de vagas livres, a tabela hash e a fila.

Todas as medidas são guardadas em **centímetros inteiros** (`m_to_cm`), para evitar erros de arredondamento ao comparar posições.

---

## Estruturas de dados

| Estrutura | Implementação | Guarda |
|---|---|---|
| **Tabela hash** | encadeamento separado, `h(k) = k mod m`, `m` primo | todos os veículos (estacionados e na fila), indexados pelo `id` |
| **Árvore rubro-negra de vagas** | `available_parking_spaces` (`type 0`) | vagas livres, ordenadas por **tamanho** e, no empate, pela **posição** |
| **Árvore rubro-negra de trechos** | `sections_of_the_road` (`type 1`) | todos os trechos da via, livres e ocupados, ordenados pela **posição inicial** |
| **Lista encadeada** | `WaitingList` | fila de veículos aguardando vaga, em ordem de chegada |

A **árvore balanceada escolhida é a rubro-negra**: uma única implementação usada para as duas árvores, que só trocam a função de comparação (`compare_rb`).

---

## Estrutura do projeto

```
on-street-parking/
├── apps/
│   └── main.c                         # ponto de entrada e laço do menu
├── include/                           # headers públicos
│   ├── hash-table-lib.h
│   ├── linked-list-lib.h
│   ├── on-street-parking-lib.h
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
│       ├── on-street-parking-lib.c
│       ├── structures-lib.c
│       └── README.md
├── trabalho-estacionamento.pdf        # enunciado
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

O código compila sem avisos com `-Wall -Wextra -pedantic`. O Makefile também liga o **AddressSanitizer** (`-fsanitize=address`), que acusa vazamentos e acessos inválidos de memória ao final da execução.

---

## Como compilar e executar

```bash
make            # limpa, compila os objetos, o executável e a versão de depuração
make run        # executa ./bin/on-street-parking
```

### Alvos do Makefile

| Alvo | O que faz |
|---|---|
| `make` / `make all` | `clean` + `tads` + `exec` + `debug` |
| `make clean` | apaga e recria `bin/`, `obj/` e `src/debug/` |
| `make tads` | compila cada biblioteca para `obj/*.o` |
| `make exec` | liga `apps/main.c` aos objetos e gera `bin/on-street-parking` |
| `make debug` | compila tudo com `-g` e gera `src/debug/on-street-parking-debug` |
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

- **1. Estacionamento:** informe o `ID` e o tamanho em metros. Se o `ID` já existir, o programa pede outro (até duas novas tentativas); se todas falharem, o veículo é recusado.
- **2. Saída:** informe o `ID` e confirme com `1` (SIM) ou cancele com `0` (NÃO). Se a saída abrir espaço para o primeiro da fila, o programa pergunta se ele deve estacionar.
- **3. Encerrar:** libera toda a memória e sai.

### Exemplo de tela

Exemplo da seção 6 do enunciado (via de 20 m), depois da operação 12: o 88 saiu, sua vaga foi mesclada com a vaga livre à esquerda (9,00 m) e o 30, que aguardava na fila, foi estacionado em 4,50:

```
Via: 20.00 m	Ocupação: 70.50 %
[41 4.50][30 6.00][livre 3.00][52 3.60][livre 2.90]

ÁRVORE DE VAGAS LIVRES:
	3.00 (10.50) (R)
2.90 (17.10) (B)

===================================================
Load factor: 17.65 %
===================================================
0:
1: 52
...
7: 41
...
13: 30
...
===================================================

FILA DE ESPERA:
```

- **Mapa:** `[id tamanho]` para trechos ocupados, `[livre tamanho]` para vagas livres, na ordem da via.
- **Árvore de vagas:** impressa "deitada" (raiz à esquerda), no formato `tamanho (posição) (cor)`, com `R` para nó vermelho e `B` para nó preto.
- **Hash:** cada linha é uma posição da tabela, com a lista de colisões.

### Testando com um arquivo de entrada

A sequência completa do enunciado (operações 1 a 12, confirmando o 30 no final) pode ser passada por arquivo:

```bash
printf '20\n1\n41\n4.5\n1\n17\n5.2\n1\n88\n3.8\n1\n25\n4\n1\n34\n2.1\n2\n17\n1\n2\n25\n1\n1\n52\n3.6\n1\n30\n6\n2\n34\n1\n2\n88\n1\n1\n3\n' > entrada.txt
./bin/on-street-parking < entrada.txt
```

---

## Notas

Declaração usada durante o desenvolvimento para evitar o erro do ISO C sobre unidade de tradução vazia:

```c
extern int make_iso_compilers_happy;
```

---

## Autor

Pedro Henrique Oliveira Campanari: Estrutura de Dados II, IFMS Campus Três Lagoas.
