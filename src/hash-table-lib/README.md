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
    int n;
} WaitingList;
```

A `WaitingList` é a **fila de espera** do estacionamento. Ela reaproveita a `List`: como a inserção é sempre no fim (`lastest`), o primeiro da lista é o veículo que espera há mais tempo.

### Funções

| Função | Descrição | Retorno |
|---|---|---|
| `List * create_ll()` | Aloca uma lista vazia. | Ponteiro para a lista ou `NULL` |
| `WaitingList * create_wl()` | Aloca a fila de espera com uma lista vazia dentro. | Ponteiro para a fila ou `NULL` |
| `Node * create_node_ll()` | Aloca um nó (uso interno de `add_ll`). | Ponteiro para o nó ou `NULL` |
| `int add_ll(List * l, Vehicle * v)` | Insere o veículo **no fim** da lista. | `0` sucesso, `1` falha de alocação |
| `Vehicle * search_ll(List * l, int k)` | Procura sequencialmente o veículo de `id == k`. | Ponteiro para o veículo ou `NULL` |
| `int delete_one_ll(List * l, int k)` | Remove o nó do veículo `k`, tratando início, meio e fim e atualizando `start`/`lastest`. **Libera o nó e o veículo.** | `0` sucesso, `1` lista nula/vazia ou não encontrado |
| `void free_node(Node * n)` | Libera recursivamente um nó e todos os seguintes. | — |
| `void free_ll(List * l)` | Libera todos os nós e a própria lista. | — |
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
| `HashTable * create_ht(int m)` | Cria a tabela com tamanho igual ao **primeiro primo >= 2·m** e um bucket com lista vazia em cada posição. | Ponteiro para a tabela ou `NULL` |
| `Vehicle * search_ht(HashTable * ht, int k)` | Calcula `h(k)` e procura o veículo na lista daquele bucket. | Ponteiro para o veículo ou `NULL` |
| `int insert_ht(HashTable * ht, Vehicle * v)` | Insere o veículo no bucket `h(v->id)`, atualizando `n` e o fator de carga. | Código de status (tabela abaixo) |
| `int delete_one_ht(HashTable * ht, int k)` | Mostra os dados do veículo, pede confirmação ao usuário (`confirm()`) e remove. O veículo é liberado pela `delete_one_ll`. | `0` removido, `1` não removido |
| `HashTable * resize_ht(HashTable * ht)` | Cria uma tabela maior (primo >= 2·m), reinsere todos os veículos e libera a antiga. Os **mesmos** ponteiros `Vehicle *` são reaproveitados. | Ponteiro para a nova tabela |
| `void print_ht(HashTable * ht)` | Imprime o fator de carga e, para cada posição, a lista de colisões. | — |
| `void print_hash_table_config(HashTable * ht)` | Imprime `m`, `n` e o fator de carga. | — |
| `void free_ht(HashTable * ht)` | Libera as listas, os buckets, o vetor e a tabela. | — |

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
HashTable * ht = create_ht(1);          // m = 3 (primeiro primo >= 2)

insert_ht(ht, v41);                     // 41 mod 3 = 2
insert_ht(ht, v17);                     // 17 mod 3 = 2  → colisão, mesma lista

Vehicle * v = search_ht(ht, 17);        // percorre só a lista do bucket 2
print_ht(ht);                           // 2: 41 17

delete_one_ht(ht, 17);                  // pergunta SIM/NÃO e remove
free_ht(ht);
```
