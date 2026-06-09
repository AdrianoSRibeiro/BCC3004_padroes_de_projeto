#include<stdio.h>
#include"state.h"

int main () {
    printf("criando triângulo retângulo com os catetos de tamanho: 5 e 5\n");
    Triangle *triangle = new_triangle(6.0, 5.0);

    printf("seno do triângulo: %f\n", triangle->operation(triangle));

    triangle->change_state(triangle, COS);

    printf("cosseno do triângulo: %f\n", triangle->operation(triangle));

    //teste que eu fiz pra ter certeza se o state_main realmente não
    //tem visibilidade dos lados do triângulo
    // triangle->sides->adjacent_cathetus = 4.0;

    delete_triangle(triangle);

    return 0;
}
