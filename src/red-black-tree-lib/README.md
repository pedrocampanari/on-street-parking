# Documentação: Árvore Rubro-Negra

Esta biblioteca implementa a **árvore rubro-negra** usada para guardar as vagas livres e os trechos da via. Uma única implementação é usada para criar **duas árvores**, que se diferenciam pelo campo `type`.

| Arquivo | Header |
|---|---|
| `red-black-tree-lib.c` | `include/red-black-tree-lib.h` |

---

## Estruturas

```c
typedef enum { RED, BLACK } Color;

typedef struct RBNode {
    Space * s;                                // vaga/trecho guardado no nó
    Color color;                              // RED ou BLACK
    struct RBNode * left, * right, * father;  // filhos e pai
} RBNode;

typedef struct {
    RBNode * root;     // raiz
    RBNode * nil;      // sentinela (folha nula, sempre preta)
    int type;          // critério de ordenação (ver abaixo)
    int n;             // quantidade de nós na árvore
} Tree;
```

### Sentinela `nil`

Em vez de `NULL`, todas as folhas e o pai da raiz apontam para um único nó sentinela, `t->nil`, que é sempre **preto**. Isso simplifica as rotações e o rebalanceamento, porque nunca é preciso testar `NULL` antes de ler a cor de um filho.

### O campo `type` e a comparação (`compare_rb`)

| `type` | Chave de ordenação | Uso no projeto |
|---|---|---|
| `0` | `(size, pos)`: tamanho e, no empate, posição inicial | `available_parking_spaces`: vagas livres |
| `1` | `pos`: posição inicial do trecho | `sections_of_the_road`: todos os trechos da via |

`compare_rb(t, p, n)` devolve `-1`, `0` ou `1`. Com `type 0`, compara primeiro o tamanho e só usa a posição para desempatar. Isso é o que permite distinguir duas vagas de mesmo tamanho (por exemplo, duas vagas de 0,40 m). Com `type 1`, compara só a posição.

### Compartilhamento de `Space`

Os nós das duas árvores apontam para as **mesmas** `Space`. Uma vaga livre está nas duas árvores ao mesmo tempo, e um trecho ocupado só na de trechos. Por isso:

- remover um nó (`delete_rb`) libera **só o `RBNode`**, nunca a `Space`;
- o tamanho de uma vaga **não pode mudar** enquanto ela estiver na árvore de vagas livres, porque o tamanho faz parte da chave. A vaga sai da árvore antes e volta depois;
- no encerramento, só a árvore de trechos libera as `Space` (ver `free_rb`).

---

## Propriedades mantidas

1. Todo nó é vermelho ou preto.
2. A raiz é preta.
3. Toda folha (`nil`) é preta.
4. Um nó vermelho não tem filho vermelho.
5. Todos os caminhos de um nó até as folhas têm a mesma quantidade de nós pretos.

Com isso, a altura fica em `O(log n)`, e inserção, remoção e busca custam `O(log n)`.

---

## Funções

### Criação

| Função | Descrição |
|---|---|
| `Tree * create_tree_rb(int type)` | Aloca a árvore, cria a sentinela `nil` (preta, apontando para si mesma) e faz `root = nil`. |
| `RBNode * create_node_rb()` | Aloca um nó **vermelho** com ponteiros nulos. |
| `int compare_rb(Tree * t, Space * p, Space * n)` | Compara duas vagas pela chave do `type` (ver acima). |

### Inserção

| Função | Descrição |
|---|---|
| `void insertion_rb(Tree * t, Space * s)` | Cria um nó vermelho para `s`, desce a árvore usando `compare_rb` e o pendura como folha. Em seguida corrige as violações (pai vermelho) com **recoloração** quando o tio é vermelho, ou com **rotações** quando o tio é preto. Ao final, pinta a raiz de preto e incrementa `n`. |

### Rotações

| Função | Descrição |
|---|---|
| `void left_rot_rb(Tree * t, RBNode * x)` | Rotação à esquerda: o filho direito `y` de `x` sobe e `x` vira filho esquerdo de `y`. |
| `void right_rot_rb(Tree * t, RBNode * y)` | Rotação à direita: o espelho da anterior. |

As duas atualizam `root` quando o nó girado era a raiz.

### Remoção

| Função | Descrição |
|---|---|
| `void delete_rb(Tree * t, RBNode * z)` | Remove o nó `z`. Com até um filho, `z` é substituído por esse filho. Com dois filhos, `z` é substituído pelo seu sucessor (o mínimo da subárvore direita), e **o nó é movido**, não apenas o conteúdo; assim, ponteiros para outros nós continuam válidos. Se a cor removida era preta, chama `delete_fixup_rb`. Decrementa `n` e libera o nó `z`. |
| `void transplant_rb(Tree * t, RBNode * u, RBNode * v)` | Coloca a subárvore `v` no lugar de `u`, ajustando o pai. |
| `void delete_fixup_rb(Tree * t, RBNode * x)` | Restaura as propriedades depois da remoção, tratando os quatro casos clássicos (irmão vermelho; irmão preto com dois filhos pretos; irmão preto com filho próximo vermelho; irmão preto com filho distante vermelho). |
| `RBNode * tree_sucessor(Tree * t, RBNode * z)` | Desce sempre à esquerda a partir de `z` e devolve o **mínimo** da subárvore. Usado por `delete_rb`. |

### Busca

Todas descem a árvore a partir da raiz, **sem percorrê-la por completo** (`O(log n)`).

| Função | Árvore | Descrição |
|---|---|---|
| `RBNode * search_rb(Tree * t, Space * k)` | qualquer | Busca exata pela chave de `k` (usa `compare_rb`). Devolve o nó ou `NULL`. |
| `RBNode * query_space_rb(Tree * t, Vehicle * v)` | vagas livres | **Menor vaga que comporta o veículo**: se o nó comporta `v`, vira candidato e a busca segue à esquerda (procurando algo menor que ainda sirva); senão, segue à direita. Devolve o último candidato ou `NULL`. |
| `RBNode * query_space2_rb(Tree * t, int pos)` | trechos | **Antecessor**: o nó com a maior posição **menor** que `pos` (o trecho à esquerda). Devolve `NULL` se não houver. |
| `RBNode * query_space3_rb(Tree * t, int pos)` | trechos | **Sucessor**: o nó com a menor posição **maior** que `pos` (o trecho à direita). Devolve `NULL` se não houver. |

### Estacionamento e saída

| Função | Descrição |
|---|---|
| `void searchForSpace(Tree * t, Tree * u, Vehicle * v, WaitingList * wl)` | Estaciona o veículo. `t` é a árvore de vagas livres e `u` a de trechos. Se `query_space_rb` não achar vaga, coloca o veículo na fila `wl`. Se achar, liga vaga e veículo (`s->v = v`, `v->space = s`), ajusta o tamanho da vaga ao do veículo, remove o nó da árvore de vagas e, se sobrar espaço, cria uma nova `Space` com a sobra (começando em `pos + tamanho do veículo`) e a insere nas duas árvores. |
| `void merge_space_rb(Tree * t, Tree * u, Space * s)` | Libera o trecho `s` (que acabou de perder o veículo) e o **mescla com os vizinhos livres**. Detalhado abaixo. |

#### Como funciona a mescla (`merge_space_rb`)

O trecho `s` **sempre sobrevive** e "engole" os vizinhos livres:

1. `s->v = NULL`.
2. **Sucessor** (`query_space3_rb`): se estiver livre, sai da árvore de vagas (achado com `search_rb`), sai da árvore de trechos, `s->size` cresce e a `Space` do vizinho é liberada.
3. **Antecessor** (`query_space2_rb`): se estiver livre, sai das duas árvores, `s` passa a começar na posição dele (`s->pos = esq->pos`), `s->size` cresce e a `Space` do vizinho é liberada.
4. `s` é inserido na árvore de vagas livres, uma vez só, no final.

Mudar `s->pos` sem reinserir `s` na árvore de trechos é seguro: o antecessor era o vizinho **imediato** e já foi removido, então nenhum nó tem posição entre a nova e a antiga, e a ordem da árvore continua válida. As cores não dependem das chaves, então as propriedades rubro-negras também continuam valendo.

Exemplo (operação 10 do enunciado, saída do 34):

```
antes:  [52 3.60][livre 0.40][34 2.10][livre 0.40]
                   17,10      17,50     19,60
depois: [52 3.60][livre 2.90]
                   17,10
```

### Consultas e impressão

| Função | Descrição |
|---|---|
| `int occupied_rb(Tree * t, RBNode * r)` | Soma recursivamente o `size` dos trechos ocupados, em centímetros. Usada para calcular a porcentagem de ocupação da via. |
| `void inOrderPrint(Tree * t, RBNode * r)` | Percurso em ordem que imprime o **mapa da via**: `[livre <tamanho>]` para vagas livres e `[<id do veículo> <tamanho>]` para ocupadas. |
| `void print_rb(Tree * t, RBNode * r, int i)` | Imprime a árvore "deitada", com a raiz à esquerda e um recuo por nível (direita em cima, esquerda embaixo), no formato `tamanho (posição) (cor)`: `R` vermelho, `B` preto. |

### Liberação de memória

| Função | Descrição |
|---|---|
| `void free_node_rb(Tree * t, RBNode * r)` | Libera os nós da subárvore em **pós-ordem** (filhos antes do pai). Na árvore de trechos (`type 1`), libera também a `Space` de cada nó; na de vagas livres, só os nós, porque as `Space` são compartilhadas. |
| `void free_rb(Tree * t)` | Libera todos os nós, a sentinela `nil` e a struct `Tree`. |

---

## Exemplo de saída de `print_rb`

Árvore de vagas livres depois da operação 8 do enunciado, com duas vagas de 0,40 m desempatadas pela posição:

```
	5.20 (4.50) (R)
0.40 (19.60) (B)
	0.40 (17.10) (R)
```

Lendo com a cabeça inclinada para a esquerda: a raiz `0.40 (19.60)` é preta e tem dois filhos vermelhos; `0.40 (17.10)` fica à esquerda porque, no empate de tamanho, a posição menor vem antes.

---

## Exemplo de uso

```c
Tree * livres  = create_tree_rb(0);     // ordenada por (tamanho, posição)
Tree * trechos = create_tree_rb(1);     // ordenada por posição

Space * via = create_space(0, 2000);    // posição 0, 20,00 m (em cm)
insertion_rb(trechos, via);
insertion_rb(livres,  via);             // a mesma Space nas duas árvores

searchForSpace(livres, trechos, v, fila);       // estaciona v

inOrderPrint(trechos, trechos->root);   // [41 4.50][livre 15.50]
print_rb(livres, livres->root, 0);      // 15.50 (4.50) (B)

merge_space_rb(livres, trechos, v->space);      // v saiu: libera e mescla

free_rb(livres);                        // só os nós
free_rb(trechos);                       // nós + Space
```
