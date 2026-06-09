#include<stdlib.h>
#include<math.h>
#include"state.h"

//como o exemplo de padrão comportamental eu estarei
//recriando o padrão de estado

//esse é o exemplo mais simples e menos abstrato que eu fiz
//por causa que eu estava sem ideia do que fazer

//declarando a estrutura com os dados privados dos lados do triângulo

struct Triangle_sides {
    double adjacent_cathetus;
    double opposite_cathetus;
    double hypotenuse;
};

//-------------------------------------------------------------------

//funções dos métodos da estrutura triângulo

double triangle_operation (Triangle *triangle) {
    //eu originalmente iria mudar a função que o ponteiro operation
    //do triângulo aponta para, mas eu fiz assim para manter mais próximo a descrição
    //do refactoring guru sobre o padrão de estado, em que o valor retornado depende
    //do estado atual do objeto
    switch (triangle->state) {
        case SIN:
            return triangle->sides->opposite_cathetus / triangle->sides->hypotenuse;
            break;

        case COS:
            return triangle->sides->adjacent_cathetus / triangle->sides->hypotenuse;
            break;

        case TAN:
            return triangle->sides->opposite_cathetus / triangle->sides->adjacent_cathetus;
            break;

        case SEC:
            return triangle->sides->hypotenuse / triangle->sides->adjacent_cathetus;
            break;

        case CSC:
            return triangle->sides->hypotenuse / triangle->sides->adjacent_cathetus;
            break;

        case COT:
            return triangle->sides->adjacent_cathetus / triangle->sides->opposite_cathetus;
            break;
    }

    return 0.0;
}

//essa função altera o estado da estrutura triângulo
//o que fará a função triangle_operation realizar uma
//operação diferente baseado do estado novo
void triangle_change_state (Triangle *triangle, Operation newState) {
    triangle->state = newState;
}

//------------------------------------------

//construtor e destrutor do triângulo

Triangle* new_triangle (double adjacent_cathetus, double opposite_cathetus) {
    Triangle *newTriangle = malloc(sizeof(Triangle));

    if (newTriangle != NULL) {
        newTriangle->sides = malloc(sizeof(Triangle_sides));
        newTriangle->state = SIN;
        newTriangle->operation = triangle_operation;
        newTriangle->change_state = triangle_change_state;
        newTriangle->sides->adjacent_cathetus = adjacent_cathetus;
        newTriangle->sides->opposite_cathetus = opposite_cathetus;

        //encontrando a hipotenusa do triângulo por pitágoras
        newTriangle->sides->hypotenuse = sqrt(pow(adjacent_cathetus, 2) + pow(opposite_cathetus, 2));
    }

    return newTriangle;
}

void delete_triangle (Triangle *triangle) {
    if (triangle->sides != NULL) {
        free(triangle->sides);
        triangle->sides = NULL;
    }

    free(triangle);
}

//-----------------------------------
