#ifndef STRUCTURES_LIB_H
#define STRUCTURES_LIB_H


typedef enum vehicle_type { CAR, SUV, TRUCK, VAN, PICKUP } vehicle_type;

typedef struct {
    int id;
    vehicle_type type;
    float size; 
} Vehicle;

typedef struct {
    int id; 
    float size;
    Vehicle * v;
} Space;

Vehicle * create_vehicle_menu();
Space * create_space(float size);
void vehicle_print(Vehicle * v);

#endif