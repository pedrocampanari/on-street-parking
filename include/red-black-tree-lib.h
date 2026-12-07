#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H
#include "structures-lib.h" 
#include "linked-list-lib.h"

 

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
    int n;
} Tree;


Tree *create_tree_rb(int type);
RBNode * create_node_rb();
RBNode *search_rb(Tree *t, float k, int v);
int remove_node_rb(Tree * t, Tree * u, RBNode * n);
void delete_fixup_rb(Tree * t, RBNode * x);
void transplant_rb(Tree * t, RBNode * u, RBNode *v);
void delete_rb(Tree * t, RBNode * z);
RBNode * tree_sucessor(Tree * t, RBNode * z);
float occupied_rb(Tree * t, RBNode * r);
void left_rot_rb(Tree *t, RBNode *x);
void right_rot_rb(Tree *t, RBNode *y);
void insertion_rb(Tree *t, Space * s);
RBNode * querySpace(Tree * t, RBNode *r, Vehicle *v);
void searchForSpace(Tree *t, Tree*u, Vehicle *v, WaitingList * wl);
void inOrderPrint(Tree * t, RBNode * r);
void printTreeRB(Tree  * t, RBNode * r, int i);
#endif