#include "structures-lib.h"
#include <stdlib.h>
#include <stdio.h>

Vehicle * create_vehicle() {
    Vehicle * v;
    v = (Vehicle*)  malloc(sizeof(Vehicle));
    if (v == NULL) {
        return NULL;
    }
    v->space = NULL;
    return (v == NULL)? NULL: v;
}

int id_generator(){
    static int id = 1;
    return id++;
}

int m_to_cm(double m) {
    return (int)(m * 100.0 + 0.5);
}

Space * create_space(int pos, int size) {
    Space * s = (Space *) malloc (sizeof(Space));
    if (s == NULL) {
        printf("ERR: Falha ao alocar vaga\n" );
        return NULL;
    }

    s->id = id_generator();
    s->size = size;
    s->pos = pos;
    s->v = NULL;

    return s;
}

void free_vehicle(Vehicle * v) {
    free(v);
}

Vehicle * create_vehicle_menu() {
    Vehicle * v;
    v = create_vehicle();
    if (v == NULL) {
        printf("ERR: Falha ao alocar veiculo.");
        return NULL;
    }

    printf("\nID: ");
    scanf("%d", &v->id);
    printf("TAMANHO(m): ");
    double m;
    scanf("%lf", &m);
    v->size = m_to_cm(m);
    return v;
}

void vehicle_print(Vehicle * v) {
    printf("\n\tDADOS DO VEÍCULO:\n");
    printf("\tID: %d", v->id);
    printf("\tTAMANHO: %.2f\n", v->size/100.0);
}