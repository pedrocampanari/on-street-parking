#include "red-black-tree-lib.h"
#include <stdlib.h>
#include <stdio.h>

Tree *create_tree_rb(int type) {
    Tree* t = NULL;
    t = (Tree *) malloc(sizeof(Tree));
    t->root = NULL;
    t->nil = create_node_rb();
    t->nil->color = BLACK;
    t->root = t->nil;
    t->type = type;
    
    return (t == NULL)? NULL: t;
}

RBNode * create_node_rb() {
    RBNode * n = (RBNode *) malloc (sizeof (RBNode));
    if (n == NULL) {
        printf("ERR: Erro ao criar n'o - 'create_node_rb'\n");
        return NULL;
    }

    n->father = NULL;
    n->left = NULL; 
    n->right = NULL;
    n->s = NULL;
    n->color = RED;

    return n;
}

void insertion_rb(Tree * t, Space * s) {
    if (t == NULL){
        printf("ERR: Arvore nula\n");
        return;
    }

    if (s == NULL) {
        printf("ERR: Vaga Nula\n");
        return;
    }

    RBNode * z = create_node_rb();
    if (z == NULL) {
        return;
    }

    z->s = s;
    z->left = t->nil;
    z->right = t->nil;

    RBNode *y = t->nil;
    RBNode *x = t->root;

    float z_id, y_id, x_id;

    z_id = (!t->type) ? (z->s->size) : ((int) (z->s->id));

    if(y->s != NULL && x->s != NULL) {
        y_id = y->s->size;
        x_id = z->s->size;

        if(t->type != 0) {
            y_id = (int) y->s->id;
            x_id = (int) x->s->id;
        }
    }

    while (x != t->nil) {
        y = x;
        if (z_id < x_id) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    z->father = y;
    if (y == t->nil) {
        t->root = z; 
    } else if (z_id < y_id) {
        y->left = z;
    } else {
        y->right = z;
    }

    while (z->father->color == RED) {
        if (z->father == z->father->father->left) {
            RBNode *uncle = z->father->father->right;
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
            RBNode *uncle = z->father->father->left;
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

RBNode * merge_node() {
    RBNode * n = create_node_rb();


}

RBNode *search_rb(Tree *t, int k) {
    RBNode *x = t->root;
    while (x != t->nil && x->s->id != k) {
        x = (k < x->s->id)? x->left : x->right;
    }
    if (x == t->nil) {
        return NULL;
    }
    return x;
}


void left_rot_rb(Tree *t, RBNode * x) {
    RBNode * y = x->right;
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

void right_rot_rb(Tree *t, RBNode *y){
    RBNode *x = y->left;
    y->left = x->right;

    if (x->right != t->nil) {
        x->right->father = y;
    }
    
    x->father = y->father;

    if(y->father == t->nil) {
        t->root = x;
    } else if (y == y->father->right) {
        y->father->right = x;
    } else {
        y->father->left = x;
    }
    x->right = y;
    y->father = x;
}

void inOrderPrint(RBNode * r) {
    if (r == NULL){
        return;
    }
    inOrderPrint(r->left);    
    printf("[%d %.2f]", r->s->v == NULL? "livre": r->s->v->id, r->s->size);
    inOrderPrint(r->right);    
    printf("\n");
}

void imprimirEmOrdem(RBNode *raiz, RBNode *nil, int type) {
    if (raiz == nil || raiz == NULL) return;

    static int nivel = 0;

    nivel++;
    imprimirEmOrdem(raiz->right, nil, type);
    nivel--;

    for (int i = 0; i < nivel; i++) {
        printf("      ");
    }
    if (type){
        printf("%d (%c)\n", raiz->s->id, raiz->color == RED ? 'V' : 'P');
    } else {
        printf("%.2f (%c)\n", raiz->s->size, raiz->color == RED ? 'V' : 'P');
    }
    nivel++;
    imprimirEmOrdem(raiz->left, nil, type);
    nivel--;
}
