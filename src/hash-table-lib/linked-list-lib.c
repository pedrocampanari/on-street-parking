#include "linked-list-lib.h"
#include "structures-lib.h"
#include <stdlib.h> 
#include <stdio.h>

typedef struct node {
    Vehicle *vehicle;
    struct node * next;
} Node;

typedef struct list {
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
    return n; 
}

void add_ll(List * l, Vehicle * v) {
    Node * n = create_node_ll();
    if (n == NULL) {
        return;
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
}


void search(List * l, int car_id) {
    Node * n = l->start; 
    while (n->next != NULL) {
        if (n->vehicle->id == car_id) {
            vehicle_print(n->vehicle);
            break;
        }
        n = n->next;
    }
}

void delete_one_ll(List * l, int car_id){
    Node * n = l->start;
    if (n == NULL) {
        printf("ERR: Lista Vazia - Remoção inválida");
        return;
    }
    if (n == l->lastest) {
        
    }
    if (n->vehicle->id == l->lastest->vehicle) {
        l->lastest = NULL;
        l->size = NULL;
        free(n);
    }

}
void free_ll(List * l) {

}