#include "hash-table-lib.h"
#include "red-black-tree-lib.h"
#include "on-parking-street-lib.h"
#include "structures-lib.h"
#include <stdio.h>
#include <stdlib.h>




float track_length;
Tree * available_parking_spaces = NULL;
Tree * sections_of_the_road = NULL;
HashTable * vehicles_list = NULL;



int first_allocation() {
    if (available_parking_spaces == NULL && sections_of_the_road == NULL && vehicles_list == NULL) {
        int initial_size = 1;
        available_parking_spaces = create_tree_rb();
        sections_of_the_road = create_tree_rb();
        vehicles_list = create_ht(initial_size);

        if (available_parking_spaces == NULL) {
            printf("ERR: falha ao alocar arvore 'avaliable_parking_spaces'\n");
            return 1;
        }
        if (sections_of_the_road == NULL) {
            printf("ERR: falha ao alocar arvore 'sections_of_the_road'\n");
            return 1;
        }

        if (vehicles_list == NULL) {
            printf("ERR: falha ao alocar tabela hash 'vehicles_list'\n");
            return 1;
        }

        Space * s = create_space(track_length);
        Space * s1 = create_space(track_length+1);
        Space * s2 = create_space(track_length+5);
        Space * s3 = create_space(track_length+1);
        Space * s4 = create_space(track_length+2);
        insertion_rb(sections_of_the_road, s);
        insertion_rb(sections_of_the_road, s1);

        insertion_rb(sections_of_the_road, s2);
        insertion_rb(sections_of_the_road, s3);
        insertion_rb(sections_of_the_road, s4);



        imprimirEmOrdem(sections_of_the_road->root, sections_of_the_road->nil); 
    }
    return 0;
}

void park_vehicle() {
    //Condicao de primeira alocacao
    if (first_allocation()) {
        printf("ERR: Falha de alocacao fatal, encerrando programa...");
        exit(1);
    }

    Vehicle * v;
    v = create_vehicle_menu();
    if (v == NULL) {
        return;
    }

    if (((float)(vehicles_list->n + 1)/(float)(vehicles_list->m))* 100 > 70) {
        printf("\n===================================================\n"); 
        printf("REDIMENSIONANDO TABELA HASH\n");
        vehicles_list = resize_ht(vehicles_list);
    }

    int statusCode = insert_ht(vehicles_list, v);
    if (statusCode != 200) {
        if (statusCode == 401) {
            int i = 0;
            do {
                printf("Por-favor, informe um ID diferente: ");
                scanf("%d", &v->id); // ISSO ta dando pau 
                i++;
            } while (insert_ht(vehicles_list, v) != 201 && i < 2); 
        }
    }

    print_ht(vehicles_list);
}

void leaving_park() {
    if (first_allocation()){
        printf("ERR: Falha de alocacao fatal, encerrando programa...");
        exit(1);
    }
    if (vehicles_list->n == 0) {
        printf("ERR: Não foi possível remover, sem veículos registrados\n");
        return;
    }

    int k;
    printf("\nInforme o ID do veículo desejado: ");
    scanf(" %d", &k);
    delete_one_ht(vehicles_list, k); // Sem tratar erro por enquanto

}

int confirm() {
    int opt;
    for (int i = 2; i >= 0; i--) {
        printf("\t 1. SIM\n");
        printf("\t 0. NÃO\n");
        printf("\nDigite uma opcao: ");
        scanf("%d", &opt);
        if (!(opt == 0 || opt == 1)) {
            printf("\nERR: Opcao inv'alida, restam %d tentativas!\n", i);
            break;
        }
        return opt;
    }
    return 0;
}



void free_up_memory() {
    free(available_parking_spaces);
    free(sections_of_the_road);
    free_ht(vehicles_list);
}

void clear_buffer() {
    int c;
    while ((c = fgetc(stdin)) != '\n' && c != EOF) {};
}
void list_options() {
    printf("\n===================================================\n"); 
    printf("\n\tOPERAÇÕES: \n"); 
    printf("\t1. Estacionamento de Veículo\n"); 
    printf("\t2. Saída de Veículo\n"); 
    printf("\t3. Encerrar programa\n"); 
    printf("\n===================================================\n"); 
    printf("Digite uma opção: ");
}

void start_application() {
    printf("Comprimento M da via: ");
    scanf("%f", &track_length);

}

