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
    float load_factor;
} HashTable;

HashTable * create_ht(int m);
HashTable * resize_ht(HashTable * ht);
int insert_ht(HashTable * ht, Vehicle * v);
void print_ht(HashTable * ht);
void print_hash_table_config(HashTable * ht);
int delete_one_ht(HashTable * ht, int k);
Vehicle * search_ht(HashTable * ht, int k);
void free_vehicles_ht(HashTable * ht);
void free_ht(HashTable * ht);

#endif