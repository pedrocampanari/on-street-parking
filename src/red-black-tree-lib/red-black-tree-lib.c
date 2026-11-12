#include "red-black-tree-lib.h"
#include <stdlib.h>

typedef enum { RED, BLACK } Color;

typedef struct Node {
    int key;
    Color color;
    struct Node *left, *right, *father;
} Node;

typedef struct Tree{
    Node *root;
    Node *nil;
} Tree;


Tree *create_tree_rb() {
    Tree* t = NULL;
    t = (Tree *) malloc(sizeof(Tree));
    return (t == NULL)? NULL: t;
}

Node *search_rb(Tree *t, int k) {
    Node *x = t->root;
    while (x != t->nil && x->key != k) {
        x = (k < x->key)? x->left : x->right;
    }
    if (x == t->nil) {
        return NULL;
    }
    return x;
}


void left_rot_rb(Tree *t, Node *x) {
    Node *y = x->right;
    x->right = y->left;

    if (y->left != t->nil) {
        y->left->father = x;
    }

    y->father = x->father;

    if(x->father == t->nil) {
        t->root = y;
    } else if (x == x->father->left) {
        x->father->left = y;
    } else {
        x->father->right = y;
    }
    y->left = x;
    x->father = y;
}

void right_rot_rb(Tree *t, Node *y){
    Node *x = y->left;
    x->left = y->right;

    if (y->right != t->nil) {
        y->right->father = x;
    }
    
    y->father = x->father;

    if(x->father == t->nil) {
        t->root = y;
    } else if (x == x->father->right) {
        x->father->right = y;
    } else {
        x->father->left = y;
    }
    y->right = x;
    x->father = y;
}

void correct_insertion_rb(Tree *t, Node *z) {
    while (z->father->color == RED) {
        if (z->father == z->father->father->left) {
            Node *uncle = z->father->father->right;
            if (uncle->color == RED) {
                z->father->color = BLACK;
                uncle->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            } else {
                if (z == z->father->right) {
                    z = z->father;
                    left_rot_rb(t, z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                right_rot_rb(t, z->father->father);
            }
        } else {
            Node *uncle = z->father->father->left;
            if (uncle->color == RED) {
                z->father->color = BLACK;
                uncle->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            } else {
                if (z == z->father->left) {
                    z = z->father;
                    right_rot_rb(t, z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                left_rot_rb(t, z->father->father);
            }
        }
    }
    t->root->color = BLACK;
}
