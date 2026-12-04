#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H
#include "structures-lib.h" 
 

typedef enum { RED, BLACK } Color;

typedef struct RBNode{
    Space * s;
    Color color;
    struct RBNode * left, * right, * father;
} RBNode;

typedef struct {
    RBNode * root;
    RBNode * nil;
} Tree;


Tree *create_tree_rb();
RBNode * create_node_rb();
RBNode *search_rb(Tree *t, int k);

void left_rot_rb(Tree *t, RBNode *x);
void right_rot_rb(Tree *t, RBNode *y);
void insertion_rb(Tree *t, Space * s);



void imprimirEmOrdem(RBNode *raiz, RBNode *nil); // Lembrar de apagar
#endif