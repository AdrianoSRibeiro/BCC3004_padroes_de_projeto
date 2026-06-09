#pragma once

//enum de controle para o método
//operação da estrutura triângulo
typedef enum {
    SIN,
    COS,
    TAN,
    SEC,
    CSC,
    COT,
}Operation;

typedef struct Triangle_sides Triangle_sides;

typedef struct Triangle {
    Triangle_sides *sides;

    Operation state;
    double (*operation)(struct Triangle *triangle);
    void (*change_state)(struct Triangle *triangle, Operation newState);
}Triangle;

Triangle* new_triangle (double adjacent_cathetus, double opposite_cathetus);

void delete_triangle (Triangle *triangle);
