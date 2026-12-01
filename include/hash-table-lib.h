#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "linked-list-lib.h"

typedef struct {
    List * list;
} Bucket;

typedef struct {
    Bucket ** b;
    int m;
    int n;
    int m_hash_func;
    float load_factor;
} HashTable;

HashTable * create_ht(int m);
int insert_ht(HashTable * ht, Vehicle * v);
void print_ht(HashTable * ht);
void print_hash_table_config(HashTable * ht);

#endif