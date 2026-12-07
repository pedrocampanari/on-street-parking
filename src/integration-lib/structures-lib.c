#include "structures-lib.h"
#include <stdlib.h>
#include <stdio.h>

Vehicle * create_vehicle() {
    Vehicle * v;
    v = (Vehicle*)  malloc(sizeof(Vehicle));
    if (v == NULL) {
        return NULL;
    }
    return (v == NULL)? NULL: v;
}

int id_generator(){
    static int id = 1;
    return id++;
}

Space * create_space(float size) {
    Space * s = (Space *) malloc (sizeof(Space));
    if (s == NULL) {
        printf("ERR: Falha ao alocar vaga\n" );
        return NULL;
    }

    s->id = id_generator();
    s->size = size;
    s->v = NULL;

    return s;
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

    printf("\n\t0. CANCELAR\n");
    printf("\t1. CARRO\n");
    printf("\t2. SUV\n");
    printf("\t3. CAMINHAO\n");
    printf("\t4. VAN\n");
    printf("\t5. CAMINHONETE\n");

    int type;
    do {
        printf("TIPO: ");
        scanf("%d", &type);
        switch(type) {
            case 1: {
                v->type = CAR;
                break;
            }
            case 2: {
                v->type = SUV;
                break;
            }
            case 3: {
                v->type = TRUCK;
                break;
            }
            case 4: {
                v->type = VAN;
                break;
            }
            case 5: {
                v->type = PICKUP;
                break;
            }
            case 0: {
                printf("OK. Cancelando inserção\n");
                return NULL;
            }
            default: {
                printf("ERR: Digito inválido.\n");
            }
        }
    } while (!((type >= 0) && (type <= 5)));
    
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