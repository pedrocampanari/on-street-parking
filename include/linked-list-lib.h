#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "structures-lib.h"



typedef struct Node{
    Vehicle *vehicle;
    struct Node * next;
} Node;

typedef struct {
    Node * start;
    Node * lastest;
    int size;
} List;

typedef struct  {
    List * list;
    int n;
} WaitingList;


List * create_ll();
WaitingList * create_wl();

int add_ll(List * l, Vehicle * v);
Vehicle * search_ll(List * l, int k);
int delete_one_ll(List * l, int k);
void free_ll(List * l);
void free_node(Node * n);
void print_ll(List * l);
Vehicle * delete_one_wl(List * l);
#endif