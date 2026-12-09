#include "hash-table-lib.h"
#include "structures-lib.h" 
#include "on-street-parking-lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h> 


unsigned int h(int k, int m) {
    return k % m;
}


int is_prime(int n){
    if (n <= 1) {
        return 0;
    }

    int limit = (int)sqrt(n);
    
    for (int i = 2; i <= limit; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}
int prime_generator(int m) {
    int length = m;
    if (m % 2 == 0) {
        length++;
    }

    while(!is_prime(length)) {
        length+=2;
    }
    return length;
}

void load_factor_updater_ht(HashTable *ht) {
    ht->load_factor = ((float) ht->n / (float) ht->m) * 100;
}

HashTable * resize_ht(HashTable * ht) {
    if (ht == NULL) {
        return NULL;
    }

    HashTable * new_ht = create_ht((ht->m));
    for (int i = 0; i < ht->m; i++) {
        Bucket * b = ht->b[i];
        Node * n = b->list->start;
        while(n != NULL){
            Vehicle * v = n->vehicle;
            insert_ht(new_ht, v);
            n = n->next;
        }
    }
    free_ht(ht);
    return new_ht;
}

void print_hash_table_config(HashTable * ht) {
    printf("\n---------------------------------------------------\n"); 
    printf("M: %d\n", ht->m);
    printf("N: %d\n", ht->n);
    printf("LOAD FACTOR: %.2f", ht->load_factor);
    printf("\n---------------------------------------------------\n"); 
}


HashTable * create_ht(int m) {  
    HashTable * ht = (HashTable *) malloc(sizeof(HashTable)); 
    if (ht == NULL) {
        printf("ERR: Falha ao alocar Tabela Hash\n");
        return NULL;
    }

    ht->n = 0;
    ht->m = prime_generator(m * 2); // Pesquisar como redimensionar tabela hash
    load_factor_updater_ht(ht);

    ht->b = (Bucket**) malloc(sizeof(Bucket*) * ht->m);
    if (ht->b == NULL) {
        printf("ERR: Falha ao alocar Bucket em Tabela Hash\n");
        free(ht);
        return NULL;
    }

    for(int i = 0; i < ht->m; i++) {
        ht->b[i] = (Bucket*) malloc(sizeof(Bucket));
        ht->b[i]->list = create_ll();
    }

    printf("GOOD: Tabela Hash criada com sucesso.");  
    // print_hash_table_config(ht);      
    return ht;
}

Vehicle * search_ht(HashTable *ht, int k) {
    if (ht == NULL) {
        printf("ERR: Falha ao buscar, sem Tabela Hash no parametro.\n");
        return NULL;
    }

    int hash = h(k, ht->m);
    Vehicle * v = search_ll(ht->b[hash]->list, k);

    if (v != NULL) {
        return v;
    }
    return NULL;
}

int insert_ht(HashTable * ht, Vehicle * v) {
    if (ht == NULL) {
        printf("ERR(404): Falha ao inserir, sem Tabela Hash no parametro.\n");
        return 404;
    }

    int hash = h(v->id, ht->m);
    

    if (search_ht(ht, v->id) != NULL) {
        printf("ERR(401): existe veiculo de mesmo 'id'.\n");
        return 401;
    }

    if (add_ll(ht->b[hash]->list, v)){
        printf("ERR(500): Veiculo n~ao foi inserido.\n");
        return 500;
    }

    ht->n++;
    load_factor_updater_ht(ht);
    printf("\nGOOD(201): ID(%d) inserido com sucesso.", v->id);    
    return 201;
}

int delete_one_ht(HashTable * ht, int k) {
    if (ht == NULL) {
        printf("ERR: Falha ao remover, sem Tabela Hash no parametro.\n");
        return 1;
    }
    Vehicle * v = search_ht(ht, k); 

    if (v == NULL) {
        printf("ERR: Veiculo n~ao encontrado.\n");
        return 1;
    }

    printf("\nDeseja remover o veiculo? ");
    vehicle_print(v);
    
    if (confirm() == 0) {
        return 1;
    }

    int hash = h(k, ht->m);
    if (delete_one_ll(ht->b[hash]->list, k)){
        printf("ERR: Falha ao remover veiculo.\n");
        return 1;
    }

    ht->n--;
    load_factor_updater_ht(ht);
    printf("GOOD: Feito com sucesso.");    
    return 0;
}

void free_vehicles_ht(HashTable * ht) {
    if (ht == NULL) {
        return;
    }

    for (int i = 0; i < ht->m; i++) {
        Node * n = ht->b[i]->list->start;
        while (n != NULL) {
            free (n->vehicle);
            n = n->next;
        }
    }
}

void free_ht(HashTable * ht){
    if (ht == NULL) {
        return;
    }

    if (ht->b != NULL) {
        for (int i = 0; i < ht->m; i++) {
            if (ht->b[i] != NULL) {
                free_ll(ht->b[i]->list);
                free(ht->b[i]);
            }
        }
        free(ht->b);
    }
    free(ht);
}


void print_ht(HashTable * ht) {
    printf("\n\n===================================================\n"); 
    printf("Load factor: %.2f %%", ht->load_factor);
    printf("\n===================================================\n"); 
    for (int i = 0; i < ht->m; i++) {
        printf("%d:", i);
        print_ll(ht->b[i]->list); 
        printf("\n");
    }
    printf("===================================================\n"); 
}
