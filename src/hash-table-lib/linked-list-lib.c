#include "linked-list-lib.h"
#include "structures-lib.h"
#include <stdlib.h> 
#include <stdio.h>

typedef struct Node{
    Vehicle *vehicle;
    struct Node * next;
} Node;

typedef struct List {
    Node * start;
    Node * lastest;
    int size;
} List;

List * create_ll() {
    List * l = NULL; 
    l = (List*) malloc(sizeof(List));

    if (l == NULL) {    
        return NULL;
    }

    l->start = NULL;
    l->lastest = NULL;
    l->size = 0;
    return l;
}

Node * create_node_ll() {
    Node * n = NULL;
    n = (Node*) malloc(sizeof(Node));
    if (n == NULL) {
        printf("ERR: Erro ao alocar 'create_node_ll'\n");
        return NULL;
    }
    printf("GOOD: Lista encadeada criada com sucesso.\n");    
    return n; 
}

int add_ll(List * l, Vehicle * v) {
    Node * n = create_node_ll();
    if (n == NULL) {
        return 1;
    }

    n->vehicle = v;
    n->next = NULL;

    if (l->size == 0) {
        l->start = n;
        l->lastest = n;
    } else  {
        l->lastest->next = n;
        l->lastest = n;
    }
    l->size++;
    return 0;
}


Vehicle * search_ll(List * l, int k) {
    Node * n = l->start; 
    while (n != NULL) {
        if (n->vehicle->id == k) {
            return n->vehicle;
        }
        n = n->next;
    }
    return NULL;
}

int delete_one_ll(List * l, int k){
    Node * n = l->start;
    if (n == NULL) {
        printf("ERR: Lista Vazia - Remoção inválida");
        return 1;
    }
    if (n == l->lastest) {
        
    }
    if (n->vehicle->id == l->lastest->vehicle->id) {
        l->lastest = NULL;
        l->size--;
        free(n);
    }

    return 0;

}
void free_ll(List * l) {

}

void print_ll(List * l) {
    Node * n = l->start; 
    while (n != NULL) {
        printf(" %d ", n->vehicle->id);
        n = n->next;
    }
}