#include "structures-lib.h"
#include <stdlib.h>
#include <stdio.h>



Vehicle create_vehicle_menu() {
    Vehicle v;
    int id = 2;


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

void vehicle_print(Vehicle * v) {
    printf("\n\tDADOS DO VEÍCULO:\n");
    printf("\tID: %d", v->id);
    printf("\tTIPO: %s\n", (v->type == 0)?"CAR":(v->type == 1)?"SUV":(v->type == 2)?"TRUCK":(v->type == 3)?"VAN":"PICKUP");
    printf("\tTAMANHO: %.2f\n", v->size);
}