#include "linked-list-lib.h"
#include <stdlib.h> 

typedef struct node {
    int ID;
    struct node * next;
} Node;

typedef struct list {
    Node start;
    int size;
} List;

List * create_ll() {
    List * l = NULL; 
    l = (List*) malloc(sizeof(List));

    if (l == NULL) {    
        return NULL;
    }
    return l;
}

void add_ll(List * l) {

}


List * search(int k);

void delete_one_ll(List * l, int k);
void free_ll(List * l) {

}