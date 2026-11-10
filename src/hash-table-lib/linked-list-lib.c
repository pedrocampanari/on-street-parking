#include "linked-list-lib.h"
#include <stdlib.h> 

typedef struct Node {
    int id;
    list * next;
} list;

list * create_ll() {
    list * l = NULL; 
    l = (list*) malloc(sizeof(list));

    if (l == NULL) {    
        return NULL;
    }
    return l;
}

void add_ll(list * l) {

}


list * search(int k);

void delete_one_ll(list * l, int k);
void free_ll(list * l) {

}