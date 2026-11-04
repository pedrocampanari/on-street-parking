#include "red-black-tree-lib.h"

typedef enum { RED, BLACK } Color;

typedef struct Node {
    int key;
    Color cor;
    struct Node *left, *right, *father;
} Node;

typedef struct Tree {
    Node *root;
    Node *nil;
} Tree;


Node *search(Tree *t, int k) {
    Node *x = t->root;
    while (x != t->nil && x->key != k) {
        x = (k < x->key)? x->left : x->right;
    }
    if (x == t->nil) {
        return t->nil;
    }
    return x;
}
