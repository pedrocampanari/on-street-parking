#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct Node list;
list * create_ll();
list * search(int k);

void delete_one_ll(list * l, int k);
void free_ll(list * l);

#endif