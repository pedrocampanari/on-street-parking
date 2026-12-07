# Documentação: Bibliotecas de Integração de Estruturas e Controle

Esta pasta reúne o que conecta as estruturas de dados ao problema do estacionamento: os **tipos do domínio** (veículo e vaga) e o **controle do programa** (menu, estacionar, sair, tela).

| Arquivo | Header | Responsabilidade |
|---|---|---|
| `structures-lib.c` | `include/structures-lib.h` | Tipos `Vehicle` e `Space`, criação e impressão |
| `on-parking-street-lib.c` | `include/on-parking-street-lib.h` | Estado global, operações do usuário e tela |

---

## `structures-lib`: tipos do domínio

### Estruturas

```c
typedef enum vehicle_type { CAR, SUV, TRUCK, VAN, PICKUP } vehicle_type;

typedef struct Space Space;      // declaração antecipada

typedef struct {
    int id;                      // identificação única (chave da hash)
    vehicle_type type;           // tipo do veículo
    float size;                  // tamanho em metros
    Space * space;               // vaga ocupada; NULL se estiver na fila
} Vehicle;

struct Space {
    int id;                      // identificação do trecho
    float size;                  // tamanho em metros
    Vehicle * v;                 // veículo estacionado; NULL se a vaga estiver livre
};
```

A declaração antecipada (`typedef struct Space Space;`) permite que `Vehicle` aponte para `Space` e `Space` aponte para `Vehicle`. A ligação é **nos dois sentidos**: a vaga sabe qual carro está nela e o carro sabe em qual vaga está.

### Funções

| Função | Descrição |
|---|---|
| `Vehicle * create_vehicle()` | Aloca um veículo com `space = NULL` (uso interno). |
| `Vehicle * create_vehicle_menu()` | Lê do usuário o `id`, o tipo (menu de 0 a 5, com `0` para cancelar) e o tamanho. Devolve `NULL` se a pessoa cancelar. |
| `Space * create_space(float size)` | Aloca uma vaga livre (`v = NULL`) com o tamanho dado e um `id` sequencial. |
| `int id_generator()` | Gera `id`s sequenciais (1, 2, 3, …) para as vagas, usando uma variável `static`. |
| `void vehicle_print(Vehicle * v)` | Imprime id, tipo e tamanho do veículo. |
| `void free_vehicle(Vehicle * v)` | Libera um veículo. |

---

## `on-parking-street-lib`: controle do programa

### Estado global

```c
float track_length, capacity;            // comprimento da via (m) e ocupação (%)
Tree * available_parking_spaces;         // árvore rubro-negra das vagas livres (type 0)
Tree * sections_of_the_road;             // árvore rubro-negra dos trechos da via (type 1)
HashTable * vehicles_list;               // todos os veículos (estacionados e na fila)
WaitingList * waiting_list;              // fila de espera
```

### Como as estruturas trabalham juntas

```
                 id do veículo
                      │
                      ▼
              ┌───────────────┐
              │  HashTable    │  todos os veículos
              │ vehicles_list │
              └───────┬───────┘
                      │ Vehicle->space
                      ▼
   ┌──────────────────────────────────────┐
   │               Space                  │◄── compartilhada pelas duas árvores
   └──────────────────────────────────────┘
          ▲                        ▲
          │                        │
 ┌────────┴─────────┐    ┌─────────┴─────────┐
 │ sections_of_the_ │    │ available_parking_│
 │ road  (trechos)  │    │ spaces  (livres)  │
 └──────────────────┘    └───────────────────┘

 waiting_list: veículos sem vaga, em ordem de chegada
```

### Funções públicas (`on-parking-street-lib.h`)

| Função | Descrição |
|---|---|
| `void start_application()` | Lê o comprimento `M` da via. |
| `void list_options()` | Mostra o menu: 1. estacionar, 2. saída, 3. encerrar. |
| `void park_vehicle()` | Fluxo de estacionamento (detalhado abaixo). |
| `void leaving_park()` | Fluxo de saída (detalhado abaixo). |
| `int confirm()` | Pergunta SIM (1) ou NÃO (0), com até 3 tentativas. |
| `void clear_buffer()` | Descarta o resto da linha em `stdin`. |
| `void free_up_memory()` | Libera as estruturas no fim do programa. |

### Funções internas

| Função | Descrição |
|---|---|
| `int first_allocation()` | Na primeira operação, cria as duas árvores, a hash (`create_ht(1)`) e a fila, e insere nas duas árvores uma única vaga do tamanho da via. Devolve `1` em caso de falha de alocação. |
| `void status()` | Mostra a tela completa (detalhada abaixo). |

### Fluxo: estacionar (`park_vehicle`)

1. `first_allocation()` garante que as estruturas existem.
2. `create_vehicle_menu()` lê os dados do veículo.
3. Um veículo **maior que a via** é recusado.
4. Se o fator de carga passar de 70% com a nova inserção, a hash é redimensionada (`resize_ht`).
5. `insert_ht` registra o veículo. Se o `id` já existir (status `401`), o programa pede outro `id`.
6. `searchForSpace` procura uma vaga: estaciona o veículo ou o coloca na fila.
7. `status()` mostra a tela.

### Fluxo: sair (`leaving_park`)

1. Lê o `id` e procura o veículo na hash (`search_ht`). Se não existir, avisa.
2. Se `v->space == NULL`, o veículo está na fila, e o programa avisa.
3. Guarda a vaga (`s = v->space`) **antes** de remover o veículo.
4. `delete_one_ht` pede confirmação e remove (liberando o veículo). Se a pessoa disser NÃO, nada muda.
5. Marca a vaga como livre (`s->v = NULL`) e a insere na árvore de vagas livres.
6. `status()` mostra a tela.

### A tela (`status`)

A cada operação são mostrados:

1. **Comprimento da via e ocupação**: `occupied_rb` soma os trechos ocupados, e `capacity = ocupado / M * 100`.
2. **Mapa da via**: `inOrderPrint` na árvore de trechos.
3. **Árvore de vagas livres**, com a cor de cada nó: `printTreeRB`.
4. **Tabela hash**, com as colisões e o fator de carga: `print_ht`.
5. **Fila de espera**: `print_ll`.

Exemplo:

```
Via: 20.00 m	Ocupação: 41.50 %
[41 4.50][livre 5.20][88 3.80][livre 6.50]

ÁRVORE DE VAGAS LIVRES:
6.50 (B)
	5.20 (R)

Load factor: 28.57 %
0:
...
4: 88
6: 41

FILA DE ESPERA:
```
