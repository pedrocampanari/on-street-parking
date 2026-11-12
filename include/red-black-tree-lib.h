#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

typedef struct Node Node;
typedef struct Tree Tree;

Tree *create_tree_rb();
Node *search_rb(Tree *t, int k);

void left_rot_rb(Tree *t, Node *x);
void right_rot_rb(Tree *t, Node *y);
void correct_insertion_rb(Tree *t, Node *z);

#endif