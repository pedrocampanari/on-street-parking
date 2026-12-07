#ifndef STRUCTURES_LIB_H
#define STRUCTURES_LIB_H

typedef enum vehicle_type { CAR, SUV, TRUCK, VAN, PICKUP } vehicle_type;
typedef struct Space Space; 
typedef struct {
    int id;
    vehicle_type type;
    float size; 
    Space * space;
} Vehicle;

struct Space{
    int id; 
    float size;
    Vehicle * v;
};



Vehicle * create_vehicle_menu();
Space * create_space(float size);
void vehicle_print(Vehicle * v);

#endif