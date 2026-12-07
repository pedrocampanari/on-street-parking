# Documentação: Árvore Rubro-Negra

Esta biblioteca implementa a **árvore rubro-negra** usada para guardar as vagas e os trechos da via. Uma única implementação é usada para criar **duas árvores**, que se diferenciam pelo campo `type`.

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
    int n;             // quantidade de nós inseridos
} Tree;
```

### Sentinela `nil`

Em vez de `NULL`, todas as folhas e o pai da raiz apontam para um único nó sentinela, `t->nil`, que é sempre **preto**. Isso simplifica as rotações e o rebalanceamento, porque nunca é preciso testar `NULL` antes de ler a cor de um filho.

### O campo `type`

| `type` | Chave de ordenação | Uso no projeto |
|---|---|---|
| `0` | `size` da vaga | `available_parking_spaces`: vagas livres |
| `1` | `id` da vaga | `sections_of_the_road`: todos os trechos da via |

### Compartilhamento de `Space`

Os nós das duas árvores apontam para as **mesmas** `Space`. Uma vaga livre está nas duas árvores ao mesmo tempo, e um trecho ocupado só na de trechos. Remover um nó (`delete_rb`) libera **só o `RBNode`**, nunca a `Space`.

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

### Inserção

| Função | Descrição |
|---|---|
| `void insertion_rb(Tree * t, Space * s)` | Cria um nó vermelho para `s`, desce a árvore comparando pela chave do `type` e o pendura como folha. Em seguida corrige as violações (pai vermelho) com **recoloração** quando o tio é vermelho, ou com **rotações** quando o tio é preto. Ao final, pinta a raiz de preto e incrementa `n`. |

### Rotações

| Função | Descrição |
|---|---|
| `void left_rot_rb(Tree * t, RBNode * x)` | Rotação à esquerda: o filho direito `y` de `x` sobe e `x` vira filho esquerdo de `y`. |
| `void right_rot_rb(Tree * t, RBNode * y)` | Rotação à direita: o espelho da anterior. |

As duas atualizam `root` quando o nó girado era a raiz.

### Remoção

| Função | Descrição |
|---|---|
| `void delete_rb(Tree * t, RBNode * z)` | Remove o nó `z`. Com até um filho, `z` é substituído por esse filho. Com dois filhos, `z` é substituído pelo seu sucessor (o mínimo da subárvore direita), e **o nó é movido**, não apenas o conteúdo. Se a cor removida era preta, chama `delete_fixup_rb`. Libera o nó `z`. |
| `void transplant_rb(Tree * t, RBNode * u, RBNode * v)` | Coloca a subárvore `v` no lugar de `u`, ajustando o pai. |
| `void delete_fixup_rb(Tree * t, RBNode * x)` | Restaura as propriedades depois da remoção, tratando os quatro casos clássicos (irmão vermelho; irmão preto com dois filhos pretos; irmão preto com filho próximo vermelho; irmão preto com filho distante vermelho). |
| `RBNode * tree_sucessor(Tree * t, RBNode * z)` | Desce sempre à esquerda a partir de `z` e devolve o **mínimo** da subárvore. Usado por `delete_rb`. |

### Busca e estacionamento

| Função | Descrição |
|---|---|
| `RBNode * querySpace(Tree * t, RBNode * r, Vehicle * v)` | Percorre a árvore de vagas em ordem e devolve o primeiro nó livre com `size >= v->size`. Devolve `NULL` se nenhum servir. |
| `void searchForSpace(Tree * t, Tree * u, Vehicle * v, WaitingList * wl)` | Estaciona o veículo. `t` é a árvore de vagas livres e `u` a de trechos. Se não houver vaga, coloca o veículo na fila `wl`. Se houver, liga vaga e veículo (`s->v = v`, `v->space = s`), ajusta o tamanho da vaga ao do veículo, remove o nó da árvore de vagas e, se sobrar espaço, cria uma nova `Space` com a sobra e insere nas duas árvores. |
| `RBNode * search_rb(Tree * t, float k, int v)` | Busca binária por `k`. Com `v != 0`, compara com o `id` do veículo da vaga; com `v == 0`, com a chave do `type`. |
| `int remove_node_rb(Tree * t, Tree * u, RBNode * n)` | Marca a vaga de `n` como livre e a insere na árvore `u`. Usa a função interna `coalescing_rb`. |

### Consultas e impressão

| Função | Descrição |
|---|---|
| `float occupied_rb(Tree * t, RBNode * r)` | Soma recursivamente o `size` dos trechos ocupados. Usada para calcular a porcentagem de ocupação da via. |
| `void inOrderPrint(Tree * t, RBNode * r)` | Percurso em ordem que imprime o **mapa da via**: `[livre <tamanho>]` para vagas livres e `[<id do veículo> <tamanho>]` para ocupadas. |
| `void printTreeRB(Tree * t, RBNode * r, int i)` | Imprime a árvore "deitada", com a raiz à esquerda e um recuo por nível (direita em cima, esquerda embaixo). Mostra o tamanho e a cor de cada nó: `R` vermelho, `B` preto. |

---

## Exemplo de saída de `printTreeRB`

Árvore de vagas livres com três vagas (2,00, 2,00 e 10,00):

```
        10.00 (R)
2.00 (B)
        2.00 (R)
```

Lendo com a cabeça inclinada para a esquerda: a raiz `2.00` é preta e tem dois filhos vermelhos.

---

## Exemplo de uso

```c
Tree * livres  = create_tree_rb(0);     // ordenada por tamanho
Tree * trechos = create_tree_rb(1);     // ordenada por id do trecho

Space * via = create_space(20.0);
insertion_rb(trechos, via);
insertion_rb(livres,  via);             // a mesma Space nas duas árvores

searchForSpace(livres, trechos, v, fila);

inOrderPrint(trechos, trechos->root);   // [41 4.50][livre 15.50]
printTreeRB(livres, livres->root, 0);   // 15.50 (B)
```
