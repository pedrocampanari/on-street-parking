# Documentação: Tabela Hash + Lista Encadeada

Esta biblioteca guarda **todos os veículos** do sistema, estacionados ou aguardando na fila, indexados pela identificação (`id`) do veículo. Ela é composta por dois módulos:

| Arquivo | Header | Responsabilidade |
|---|---|---|
| `hash-table-lib.c` | `include/hash-table-lib.h` | Tabela hash com encadeamento separado |
| `linked-list-lib.c` | `include/linked-list-lib.h` | Lista encadeada simples, usada nos buckets da hash e na fila de espera |

---

## Lista Encadeada (`linked-list-lib`)

### Estruturas

```c
typedef struct Node {
    Vehicle * vehicle;     // veículo guardado no nó
    struct Node * next;    // próximo nó da lista
} Node;

typedef struct {
    Node * start;          // primeiro nó
    Node * lastest;        // último nó (permite inserir no fim em O(1))
    int size;              // quantidade de nós
} List;

typedef struct {
    List * list;           // veículos aguardando, em ordem de chegada
    int n;                 // não utilizado: o tamanho da fila é list->size
} WaitingList;
```

### A fila de espera

A `WaitingList` reaproveita a `List` como **fila**:

| Operação de fila | Na `List` | Custo |
|---|---|---|
| entrar no fim | `add_ll` (insere pelo `lastest`) | `O(1)` |
| ver o primeiro | `l->start->vehicle` | `O(1)` |
| sair do início | `delete_one_wl` | `O(1)` |

Assim, o primeiro da lista é sempre o veículo que espera há mais tempo.

O mesmo veículo fica **em duas listas ao mesmo tempo**: no bucket da hash e na fila. Cada lista tem os próprios nós, que apontam para o mesmo `Vehicle`. Por isso a fila **nunca libera veículos**: quem libera é a hash.

### Funções

| Função | Descrição | Retorno |
|---|---|---|
| `List * create_ll()` | Aloca uma lista vazia. | Ponteiro para a lista ou `NULL` |
| `WaitingList * create_wl()` | Aloca a fila de espera com uma lista vazia dentro. | Ponteiro para a fila ou `NULL` |
| `Node * create_node_ll()` | Aloca um nó (uso interno de `add_ll`). | Ponteiro para o nó ou `NULL` |
| `int add_ll(List * l, Vehicle * v)` | Insere o veículo **no fim** da lista. | `0` sucesso, `1` falha de alocação |
| `Vehicle * search_ll(List * l, int k)` | Procura sequencialmente o veículo de `id == k`. | Ponteiro para o veículo ou `NULL` |
| `int delete_one_ll(List * l, int k)` | Remove o nó do veículo `k`, tratando início, meio e fim e atualizando `start`/`lastest`. **Libera o nó e o veículo** (usada pela hash na saída de um veículo). | `0` sucesso, `1` lista nula/vazia ou não encontrado |
| `Vehicle * delete_one_wl(List * l)` | Remove o **primeiro** nó (saída da fila), atualizando `start`, `lastest` e `size`. **Libera só o nó**: o veículo continua vivo, porque ainda está na hash. | O veículo removido ou `NULL` se a lista estiver vazia |
| `void free_node(Node * n)` | Libera recursivamente um nó e todos os seguintes. **Não libera os veículos.** | — |
| `void free_ll(List * l)` | Libera todos os nós e a própria lista. **Não libera os veículos.** | — |
| `void print_ll(List * l)` | Imprime os `id`s da lista na mesma linha. | — |

---

## Tabela Hash (`hash-table-lib`)

### Estruturas

```c
typedef struct {
    List * list;           // lista de colisões deste bucket
} Bucket;

typedef struct {
    Bucket ** b;           // vetor de m buckets
    int m;                 // tamanho da tabela (sempre primo)
    int n;                 // quantidade de veículos armazenados
    float load_factor;     // fator de carga, em porcentagem (n / m * 100)
} HashTable;
```

### Características

- **Função de dispersão:** método da divisão, `h(k) = k mod m`.
- **Tamanho primo:** `m` é sempre primo, gerado por `prime_generator`.
- **Tratamento de colisões:** encadeamento separado; cada bucket tem uma `List`, e veículos com o mesmo `h(k)` ficam na mesma lista.
- **Identificação única:** `insert_ht` recusa um veículo cujo `id` já esteja na tabela.
- **Estado do veículo:** não fica na tabela; é o próprio `v->space` (`NULL` = aguardando na fila, preenchido = estacionado). Quando um veículo sai da fila e estaciona, o registro dele **não é removido nem reinserido**.

### Funções auxiliares (internas)

| Função | Descrição |
|---|---|
| `unsigned int h(int k, int m)` | Função de dispersão: `k % m`. |
| `int is_prime(int n)` | Testa primalidade dividindo por `2 … √n`. |
| `int prime_generator(int m)` | Devolve o primeiro primo `>= m`, testando só ímpares. |
| `void load_factor_updater_ht(HashTable * ht)` | Recalcula `load_factor = n / m * 100`. |

### Funções públicas

| Função | Descrição | Retorno |
|---|---|---|
| `HashTable * create_ht(int m)` | Cria a tabela com tamanho igual ao **primeiro primo maior que 2·m** e um bucket com lista vazia em cada posição. Com `create_ht(1)`, `m = 3`. | Ponteiro para a tabela ou `NULL` |
| `Vehicle * search_ht(HashTable * ht, int k)` | Calcula `h(k)` e procura o veículo na lista daquele bucket. | Ponteiro para o veículo ou `NULL` |
| `int insert_ht(HashTable * ht, Vehicle * v)` | Insere o veículo no bucket `h(v->id)`, atualizando `n` e o fator de carga. | Código de status (tabela abaixo) |
| `int delete_one_ht(HashTable * ht, int k)` | Mostra os dados do veículo, pede confirmação ao usuário (`confirm()`) e remove. O veículo é liberado pela `delete_one_ll`. | `0` removido, `1` não removido |
| `HashTable * resize_ht(HashTable * ht)` | Cria uma tabela maior (primo maior que 2·m), reinsere todos os veículos e libera a antiga com `free_ht`. Os **mesmos** ponteiros `Vehicle *` são reaproveitados. | Ponteiro para a nova tabela |
| `void print_ht(HashTable * ht)` | Imprime o fator de carga e, para cada posição, a lista de colisões. | — |
| `void print_hash_table_config(HashTable * ht)` | Imprime `m`, `n` e o fator de carga. | — |
| `void free_vehicles_ht(HashTable * ht)` | Libera **todos os veículos** da tabela. Usada só no encerramento, **antes** de `free_ht`. | — |
| `void free_ht(HashTable * ht)` | Libera as listas, os buckets, o vetor e a tabela. **Não libera os veículos.** | — |

### Por que `free_ht` não libera os veículos

`resize_ht` usa `free_ht` para descartar a tabela antiga **depois** de reinserir os veículos na nova. Se `free_ht` liberasse os veículos, o redimensionamento destruiria todos eles, e as vagas ficariam apontando para memória liberada. Por isso a liberação dos veículos fica numa função separada, `free_vehicles_ht`, chamada só no fim do programa:

```c
free_vehicles_ht(vehicles_list);   // 1º: os veículos
free_ht(vehicles_list);            // 2º: listas, buckets e tabela
```

### Códigos de status de `insert_ht`

| Código | Significado |
|---|---|
| `201` | Inserido com sucesso |
| `401` | Já existe veículo com o mesmo `id` |
| `404` | Tabela nula |
| `500` | Falha ao inserir na lista do bucket |

### Redimensionamento

Antes de cada inserção, `park_vehicle` (em `integration-lib`) verifica se o fator de carga **depois** da inserção passaria de 70%. Se passar, chama `resize_ht`, que leva a tabela para o próximo primo maior que o dobro do tamanho atual.

---

## Exemplo de uso

```c
HashTable * ht = create_ht(1);          // m = 3 (primeiro primo > 2)

insert_ht(ht, v41);                     // 41 mod 3 = 2
insert_ht(ht, v17);                     // 17 mod 3 = 2  → colisão, mesma lista

Vehicle * v = search_ht(ht, 17);        // percorre só a lista do bucket 2
print_ht(ht);                           // 2: 41 17

delete_one_ht(ht, 17);                  // pergunta SIM/NÃO e remove

free_vehicles_ht(ht);                   // no encerramento
free_ht(ht);
```
