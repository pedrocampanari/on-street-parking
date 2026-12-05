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
    int type;
} Tree;


Tree *create_tree_rb(int type);
RBNode * create_node_rb();
RBNode *search_rb(Tree *t, int k);

void left_rot_rb(Tree *t, RBNode *x);
void right_rot_rb(Tree *t, RBNode *y);
void insertion_rb(Tree *t, Space * s);
void inOrderPrint(RBNode * r);


void imprimirEmOrdem(RBNode *raiz, RBNode *nil, int type); // Lembrar de apagar
#endif