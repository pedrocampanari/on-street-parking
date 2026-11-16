#include "structures-lib.h"
#include <stdlib.h>
#include <stdio.h>

Vehicle * create_vehicle() {
    Vehicle * v;
    v = (Vehicle*)  malloc(sizeof(Vehicle));
    return (v == NULL)? NULL: v;
}

void free_vehicle(Vehicle * v) {
    free(v);
}

Vehicle * create_vehicle_menu() {
    //Implementar referente a burrice do usuario - Falta
    Vehicle * v;
    v = create_vehicle();
    if (v == NULL) {
        printf("ERR: Falha ao alocar veiculo.");
        return NULL;
    }

    // Construindo menu 
    printf("\nID: ");
    scanf("%d", &v->id);
    printf("\n\t1. CARRO\n");
    printf("\t2. SUV\n");
    printf("\t3. CAMINHAO\n");
    printf("\t4. VAN\n");
    printf("\t5. CAMINHONETE\n");
    printf("TIPO: \n");
    // scanf("%d", &v->type);
    v->type = CAR;
    printf("TAMANHO(m): ");
    scanf("%f", &v->size);

    return v;
}

void vehicle_print(Vehicle * v) {
    printf("\n\tDADOS DO VEÍCULO:\n");
    printf("\tID: %d", v->id);
    printf("\tTIPO: %s\n", (v->type == 0)?"CAR":(v->type == 1)?"SUV":(v->type == 2)?"TRUCK":(v->type == 3)?"VAN":"PICKUP");
    printf("\tTAMANHO: %.2f\n", v->size);
}