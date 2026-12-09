#include "linked-list-lib.h"
#include "structures-lib.h"
#include <stdlib.h> 
#include <stdio.h>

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

WaitingList * create_wl(){
    WaitingList * wl = (WaitingList *) malloc(sizeof(WaitingList));

    if (wl == NULL) {
        return NULL;
    }

    wl->n = 0;
    wl->list = create_ll();

    return wl;
}


Node * create_node_ll() {
    Node * n = NULL;
    n = (Node*) malloc(sizeof(Node));
    if (n == NULL) {
        printf("\nERR: Erro ao alocar 'create_node_ll'");
        return NULL;
    }
    printf("\nGOOD: Nó criado com sucesso.");    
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
    if (l == NULL) {
        printf("\nERR: Lista nula - 'delete_one_ll'");
        return 1;
    }

    if (l->start == NULL) {
        printf("\nERR: Lista vazia - 'delete_one_ll'");
        return 1;
    }

    Node * n = l->start;

    if (n->vehicle->id == k) {
        l->start = n->next;
        if (l->start == NULL) {
            l->lastest = NULL;
        }
    
        l->size--;
        free(n->vehicle);
        free(n);
        return 0;
    }

    while (n->next != NULL){
        
        if (n->next->vehicle->id == k) {
            Node * aux = n->next;
            n->next = aux->next;

            if (n->next == NULL) {
                l->lastest = n;
            }

            l->size--;
            free(aux->vehicle);
            free(aux);
            return 0;
        }
        n = n->next;
    }
    printf("ERR: veículo não encontrado!\n");
    return 1;
}
void free_node(Node * n) {
    if (n == NULL) {
        return;
    }
    
    free_node(n->next);
    free(n);
}

void free_ll(List * l) {
    if (l == NULL) {
        return;
    }

    free_node(l->start);
    l->lastest = NULL;
    l->start = NULL;
    free(l);
}

void print_ll(List * l) {
    Node * n = l->start; 
    while (n != NULL) {
        printf(" %d ", n->vehicle->id);
        n = n->next;
    }
}


Vehicle * delete_one_wl(List * l) {
    if (l == NULL || l->start == NULL) {
        return NULL;
    }

    Node * n = l->start;
    Vehicle * v = n->vehicle;

    l->start = n->next;
   
    if (l->start == NULL) {
        l->lastest = NULL;
    }

    l->size--;
    free(n);

    return v;
}