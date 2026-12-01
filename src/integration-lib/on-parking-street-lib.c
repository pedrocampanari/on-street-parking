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

        available_parking_spaces = create_tree_rb();
        sections_of_the_road = create_tree_rb();
        vehicles_list = create_ht((int)track_length);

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

    int statusCode = insert_ht(vehicles_list, v);
    if (statusCode != 200) {
        if (statusCode == 401) {
            int i = 0;
            do {
                printf("Por-favor, informe um ID diferente: ");
                scanf("%d", &v->id);
                i++;
            } while (insert_ht(vehicles_list, v) != 201 || i < 2); // XOR 
        }
    }

    print_ht(vehicles_list);


}

int confirm() {
    int opt;
    for (int i = 2; i >= 0; i--) {
        printf("\t 1. SIM\n");
        printf("\t 0. NÃO\n");
        printf("\nDigite uma opcao: ");
        scanf("%d", &opt);
        if (!(opt == 0 || opt == 1)) {
            printf("ERR: Opcao inv'alida, restam %d tentativas!\n", i);
            break;
        }
        return opt;
    }
    return 0;
}



void free_up_memory() {
    free(available_parking_spaces);
    free(sections_of_the_road);
    free(vehicles_list);
}

void clear_buffer() {
    int c;
    while ((c = fgetc(stdin)) != '\n' && c != EOF) {};
}
void list_options() {
    printf("\n___________________________________________________\n"); 
    printf("\n\tOPERAÇÕES: \n"); 
    printf("\t1. Estacionamento de Veículo\n"); 
    printf("\t2. Saída de Veículo\n"); 
    printf("\t3. Encerrar programa\n"); 
    printf("\n___________________________________________________\n"); 
    printf("Digite uma opção: ");
}

void start_application() {
    printf("Comprimento M da via: ");
    scanf("%f", &track_length);

}

