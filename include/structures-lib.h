#ifndef STRUCTURES_LIB_H
#define STRUCTURES_LIB_H

typedef enum vehicle_type { CAR, SUV, TRUCK, VAN, PICKUP } vehicle_type;

typedef struct Vehicle_Struct {
    int id;
    vehicle_type type;
    float size; 
} Vehicle;


Vehicle create_vehicle_menu();
void vehicle_print(Vehicle * v);

#endif