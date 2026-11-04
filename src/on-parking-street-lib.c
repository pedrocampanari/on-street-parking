#include "hash-table-lib.h"
#include "red-black-tree-lib.h"
#include "on-parking-street-lib.h"
#include <stdio.h>
#include <stdlib.h> 

void free_up_memory() {
    
}

void clear_buffer() {
    int c;
    while ((c = fgetc(stdin)) != '\n' && c != EOF) {};
}
void list_options() {
    printf("\n\t1. Estacionamento de Veículo\n"); 
    printf("\t2. Saída de Veículo\n"); 
    printf("\t3. Encerrar programa\n"); 
    printf("\nDigite uma opção: "); 
}

