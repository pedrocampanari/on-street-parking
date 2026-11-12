#include "hash-table-lib.h"
// #include "linked-list-lib.h"
#include "structures-lib.h" 
#include "on-parking-street-lib.h"
#include <stdio.h>
#include <stdlib.h> 


unsigned int h(int k, int m) {
    return k % m;
}

void load_factor_updater_ht(HashTable *ht) {
    ht->load_factor = ht->n / ht->m;
}


HashTable * create_ht(int m) {  
    HashTable * ht = (HashTable *) malloc(sizeof(HashTable)); 
    if (ht == NULL) {
        printf("ERR: Falha ao alocar Tabela Hash\n");
        return NULL;
    }

    ht->b = (Bucket**) malloc(sizeof(Bucket*) * m);
    if (ht->b == NULL) {
        printf("ERR: Falha ao alocar Bucket em Tabela Hash\n");
        return NULL;
    }

    ht->n = 0;
    ht->m = m;
    ht->m_hash_func = 11;
    load_factor_updater_ht(ht);
    printf("GOOD: Tabela Hash criada com sucesso.");    
    
    return ht;
}

Vehicle * search_ht(HashTable *ht, int k) {
    if (ht == NULL) {
        printf("ERR: Falha ao buscar, sem Tabela Hash no parametro.\n");
        return NULL;
    }

    int hash = h(k, ht->m_hash_func);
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


    int hash = h(v->id, ht->m_hash_func);


    if (ht->b[hash]->list == NULL) { // Segmentation fault
        //segmentation fault
        ht->b[hash]->list = create_ll();
        if (ht->b[hash]->list == NULL) {
            return 500;
        }
    }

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
    printf("GOOD(201): Feito com sucesso.");    
    return 201;
}

void delete_one_ht(HashTable * ht, int k) {
    if (ht == NULL) {
        printf("ERR: Falha ao remover, sem Tabela Hash no parametro.\n");
        return;
    }
    Vehicle * v = search_ht(ht, k); 

    if (v == NULL) {
        printf("ERR: Veiculo n~ao encontrado.\n");
        return;
    }

    printf("\nDeseja remover o veiculo? ");
    vehicle_print(v);
    
    if (confirm() == 0) {
        return;
    }

    int hash = h(k, ht->m_hash_func);
    if (delete_one_ll(ht->b[hash]->list, k)){
        printf("ERR: Falha ao remover veiculo.\n");
        return;
    }

    ht->n--;
    load_factor_updater_ht(ht);
    printf("GOOD: Feito com sucesso.");    
}


// Aluno *t[100]; /* t[k]: aluno de matricula k */OK
// Aluno* buscar(int k) { return t[k]; } OK
// void inserir(Aluno *a) { t[a->matricula] = a; } OK
// void remover(int k) { t[k] = NULL; } ?