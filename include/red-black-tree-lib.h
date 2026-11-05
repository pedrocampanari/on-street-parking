#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

typedef struct Node Node;
typedef struct Tree Tree;

Tree *create_tree();
Node *search(Tree *t, int k);

void left_rot(Tree *t, Node *x);
void right_rot(Tree *t, Node *y);
void correct_insertion(Tree *t, Node *z);

#endif