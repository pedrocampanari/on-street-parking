#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct list List;
List * create_ll();
List * search(int k);

void delete_one_ll(List * l, int k);
void free_ll(List * l);

#endif