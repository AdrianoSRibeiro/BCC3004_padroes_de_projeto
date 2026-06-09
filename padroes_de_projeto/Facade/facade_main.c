#include<stdio.h>
#include"facade.h"

int main () {
    printf("criando o objeto carro\n");
    Car *car = new_car();

    printf("ligando o carro\n");
    car_start(car);

    printf("acelerando o carro\n");
    for (int i = 0; i < 7; i++) {
        car_accelerate(car);
    }

    printf("tentando ligar o carro denovo\n");
    car_start(car);

    printf("desacelerando o carro\n");
    car_desaccelerate(car);
    car_desaccelerate(car);

    car_brake(car);

    printf("desligando o carro\n");
    car_stop(car);

    printf("deletando o objeto carro\n");
    delete_car(car);
}
