#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "structures-lib.h"

typedef struct List List;
List * create_ll();

int add_ll(List * l, Vehicle * v);
Vehicle * search_ll(List * l, int k);
int delete_one_ll(List * l, int k);
void free_ll(List * l);
void print_ll(List * l);

#endif