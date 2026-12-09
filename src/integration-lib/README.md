# Documentação: Bibliotecas de Integração de Estruturas e Controle

Esta pasta reúne o que conecta as estruturas de dados ao problema do estacionamento: os **tipos do domínio** (veículo e vaga) e o **controle do programa** (menu, estacionar, sair, fila, tela e liberação de memória).

| Arquivo | Header | Responsabilidade |
|---|---|---|
| `structures-lib.c` | `include/structures-lib.h` | Tipos `Vehicle` e `Space`, criação, conversão e impressão |
| `on-street-parking-lib.c` | `include/on-street-parking-lib.h` | Estado global, operações do usuário, fila de espera e tela |

---

## `structures-lib`: tipos do domínio

### Estruturas

```c
typedef struct Space Space;      // declaração antecipada

typedef struct {
    int id;                      // identificação única (chave da hash)
    int size;                    // tamanho em centímetros
    Space * space;               // vaga ocupada; NULL se estiver na fila
} Vehicle;

struct Space {
    int id;                      // identificação sequencial do trecho
    int pos;                     // posição inicial na via, em centímetros
    int size;                    // tamanho em centímetros
    Vehicle * v;                 // veículo estacionado; NULL se a vaga estiver livre
};
```

A declaração antecipada (`typedef struct Space Space;`) permite que `Vehicle` aponte para `Space` e `Space` aponte para `Vehicle`. A ligação é **nos dois sentidos**: a vaga sabe qual carro está nela e o carro sabe em qual vaga está.

### Por que centímetros inteiros

As medidas são lidas em metros (`double`) e convertidas logo na entrada com `m_to_cm`, que faz `(int)(m * 100.0 + 0.5)`. Comparar `float` com `==` para decidir se duas vagas são vizinhas daria errado por arredondamento; com inteiros, `pos + size` de um trecho é exatamente a `pos` do seguinte.

### Funções

| Função | Descrição |
|---|---|
| `Vehicle * create_vehicle()` | Aloca um veículo com `space = NULL` (uso interno). |
| `Vehicle * create_vehicle_menu()` | Lê do usuário o `id` e o tamanho em metros, já convertido para centímetros. |
| `Space * create_space(int pos, int size)` | Aloca uma vaga livre (`v = NULL`) com a posição e o tamanho dados e um `id` sequencial. |
| `int id_generator()` | Gera `id`s sequenciais (1, 2, 3, …) para as vagas, usando uma variável `static`. |
| `int m_to_cm(double m)` | Converte metros em centímetros inteiros, arredondando. |
| `void vehicle_print(Vehicle * v)` | Imprime id e tamanho do veículo. |
| `void free_vehicle(Vehicle * v)` | Libera um veículo. |

---

## `on-street-parking-lib`: controle do programa

### Estado global

```c
int track_length;                        // comprimento da via, em cm
float capacity;                          // ocupação, em %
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
 │ road  (trechos,  │    │ spaces  (livres,  │
 │ por posição)     │    │ por tamanho+pos.) │
 └──────────────────┘    └───────────────────┘

 waiting_list: veículos sem vaga, em ordem de chegada
               (os mesmos ponteiros Vehicle * da hash)
```

### Funções públicas (`on-street-parking-lib.h`)

| Função | Descrição |
|---|---|
| `void start_application()` | Lê o comprimento `M` da via e o converte para centímetros. |
| `void list_options()` | Mostra o menu: 1. estacionar, 2. saída, 3. encerrar. |
| `void park_vehicle()` | Fluxo de estacionamento (detalhado abaixo). |
| `void leaving_park()` | Fluxo de saída (detalhado abaixo). |
| `int confirm()` | Pergunta SIM (`1`) ou NÃO (`0`). Uma resposta inválida é tratada como NÃO. |
| `void clear_buffer()` | Descarta o resto da linha em `stdin`. |
| `void free_up_memory()` | Libera todas as estruturas no fim do programa (detalhado abaixo). |

### Funções internas

| Função | Descrição |
|---|---|
| `int first_allocation()` | Na primeira operação, cria as duas árvores, a hash (`create_ht(1)`) e a fila, e insere nas duas árvores uma única vaga do tamanho da via, na posição 0. Devolve `1` em caso de falha de alocação. |
| `void query_wl()` | Oferece a vaga ao primeiro da fila depois de uma saída (detalhado abaixo). |
| `void status()` | Mostra a tela completa (detalhada abaixo). |

### Fluxo: estacionar (`park_vehicle`)

1. `first_allocation()` garante que as estruturas existem.
2. `create_vehicle_menu()` lê os dados do veículo.
3. Um veículo **maior que a via** é recusado e liberado.
4. Se o fator de carga passar de 70% com a nova inserção, a hash é redimensionada (`resize_ht`).
5. `insert_ht` registra o veículo. Se o `id` já existir (status `401`), o programa pede outro `id`, com até duas novas tentativas. Se todas falharem, o veículo é **recusado**: é liberado e não é estacionado.
6. `searchForSpace` procura a menor vaga que comporta o veículo: estaciona no início dela ou coloca o veículo na fila.
7. `status()` mostra a tela.

### Fluxo: sair (`leaving_park`)

1. Lê o `id` e procura o veículo na hash (`search_ht`). Se não existir, avisa.
2. Se `v->space == NULL`, o veículo está na fila, e o programa avisa (só veículos estacionados podem sair).
3. Guarda a vaga (`s = v->space`) **antes** de remover o veículo.
4. `delete_one_ht` pede confirmação e remove (liberando o veículo). Se a pessoa disser NÃO, nada muda.
5. `merge_space_rb` libera a vaga e a mescla com o antecessor e o sucessor livres, atualizando as duas árvores.
6. `query_wl()` verifica se o primeiro da fila agora cabe.
7. `status()` mostra a tela.

### Fila de espera (`query_wl`)

Depois de cada saída, enquanto a fila não estiver vazia:

1. Olha o primeiro da fila (`start->vehicle`), **sem remover**.
2. Se `query_space_rb` não achar vaga para ele, para: ele continua aguardando.
3. Pergunta ao usuário se ele deve estacionar (`confirm()`). Se a resposta for NÃO, para.
4. Tira o veículo do início da fila (`delete_one_wl`, que libera só o nó) e o estaciona com `searchForSpace`.

É um laço porque, depois que o primeiro estaciona, o próximo vira o que espera há mais tempo e pode caber também. O registro do veículo na hash não muda: o estado dele passa de "aguardando" para "estacionado" só porque `searchForSpace` preenche `v->space`.

### Liberação de memória (`free_up_memory`)

| Ordem | Chamada | Libera |
|---|---|---|
| — | `if (sections_of_the_road == NULL) return;` | nada: o programa foi encerrado antes de qualquer operação |
| 1 | `free_rb(available_parking_spaces)` | nós e `nil` da árvore de vagas (as `Space` são compartilhadas) |
| 2 | `free_rb(sections_of_the_road)` | nós, `nil` e **todas as `Space`** |
| 3 | `free_vehicles_ht(vehicles_list)` | **todos os veículos**, inclusive os da fila |
| 4 | `free_ht(vehicles_list)` | listas, buckets e tabela |
| 5 | `free_ll(waiting_list->list)` e `free(waiting_list)` | nós da fila e a fila |

Cada `Space` e cada veículo é liberado **uma única vez**: as `Space` pela árvore de trechos, e os veículos pela hash.

### A tela (`status`)

A cada operação são mostrados:

1. **Comprimento da via e ocupação**: `occupied_rb` soma os trechos ocupados, e `capacity = ocupado / M * 100`.
2. **Mapa da via**: `inOrderPrint` na árvore de trechos.
3. **Árvore de vagas livres**, com a posição e a cor de cada nó: `print_rb`.
4. **Tabela hash**, com as colisões e o fator de carga: `print_ht`.
5. **Fila de espera**: `print_ll`.

Exemplo (operação 12 do enunciado):

```
Via: 20.00 m	Ocupação: 70.50 %
[41 4.50][30 6.00][livre 3.00][52 3.60][livre 2.90]

ÁRVORE DE VAGAS LIVRES:
	3.00 (10.50) (R)
2.90 (17.10) (B)

Load factor: 17.65 %
1: 52
7: 41
13: 30
...

FILA DE ESPERA:
```
