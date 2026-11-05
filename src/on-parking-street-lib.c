#include "hash-table-lib.h"
#include "red-black-tree-lib.h"
#include "on-parking-street-lib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h> 


typedef enum vehicle_type { CAR, SUV, TRUCK, VAN, PICKUP } vehicle_type;

typedef struct Vehicle {
    int id;
    vehicle_type type;
    float size; 
} Vehicle;

float track_length;
Tree * available_parking_spaces = NULL;
Tree * sections_of_the_road = NULL;


Vehicle create_vehicle_menu() {
    srand(time(NULL));
    Vehicle v;
    int id = (rand() % 900000) + 100000;


    // Construindo menu 
    v.id = id;
    
    v.type = CAR;
 
    v.size = 2.3;

    printf("\n\tDADOS DO VEÍCULO:\n");
    printf("\tID: %d", id);
    printf("\tTIPO: %s\n", (v.type == 0)?"CAR":(v.type == 1)?"SUV":(v.type == 2)?"TRUCK":(v.type == 3)?"VAN":"PICKUP");
    printf("\tTAMANHO: %.2f\n", v.size);

    return v;
}


void park_vehicle() {
    //Condicao de primeira alocacao
    if (available_parking_spaces == NULL && sections_of_the_road == NULL) {

        available_parking_spaces = (Tree*) malloc(sizeof(Tree *));
        sections_of_the_road = (Tree*) malloc(sizeof(Tree *));

        if (available_parking_spaces == NULL) {
            printf("ERR: falha ao alocar arvore 'avaliable_parking_spaces'\n");
            return;
        }
        if (sections_of_the_road == NULL) {
            printf("ERR: falha ao alocar arvore 'sections_of_the_road'\n");
            return;
        }
    }

    Vehicle v = create_vehicle_menu();




}

void free_up_memory() {
    free(available_parking_spaces);
    free(sections_of_the_road);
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

