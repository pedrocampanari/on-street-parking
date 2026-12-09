#ifndef STRUCTURES_LIB_H
#define STRUCTURES_LIB_H

typedef struct Space Space; 
typedef struct {
    int id;
    int size; 
    Space * space;
} Vehicle;

struct Space{
    int id; 
    int pos;
    int size;
    Vehicle * v;
};



Vehicle * create_vehicle_menu();
Space * create_space(int pos, int size);
int m_to_cm(double m);
void vehicle_print(Vehicle * v);

#endif