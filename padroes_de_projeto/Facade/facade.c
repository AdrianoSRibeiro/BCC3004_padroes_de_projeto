#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include"facade.h"

//como o exemplo de padrão estrutural eu estarei
//recriando o padrão de fachada

//definindo a estrutura carro, e declarando todas as estruturas que compõem ela

//cada componente que compõe a classe carro é bem simples
//mas elas só servem mesmo para ilustrar potenciais
//subsistema mais complexo que poderia haver em sistemas reais
typedef struct Headlight{
    bool isOn;
    void (*change_state)(struct Headlight*, bool state);
}Headlight;

typedef struct Engine{
    bool isOn;
    void (*change_state)(struct Engine*, bool state);
}Engine;

typedef enum Transmission_shift {
    LOWER,
    RAISE,
    BRAKE,
}Transmission_shift;

typedef struct Transmission{
    int gear;
    void (*gear_shift)(struct Transmission*, Transmission_shift shift);
}Transmission;

//essa é a estrutura de fachada carro, a qual serve para
//fazer uma abstração sobre o sistema como um todo, permitindo
//que quem está se utilizando dele não precise se preocupar em
//manipular múltiplos elementos distintos
struct Car {
    Headlight *headlight;
    Engine *engine;
    Transmission *transmission;
};

//-----------------------------------------------------------------------------

//funções privadas que funcionam como os métodos dos componentes do carro

void headlight_switch_state (Headlight* headlight, bool state) {
    headlight->isOn = state;
}

void engine_change_state (Engine* engine, bool state) {
    engine->isOn = state;
}

void transmission_gear_shift (Transmission* transmission, Transmission_shift shift) {
    if (shift == RAISE && transmission->gear < 6) {
        transmission->gear++;
    }
    else if (shift == LOWER && transmission->gear > 0) {
        transmission->gear--;
    }
    else if (shift == BRAKE && transmission->gear > 0) {
        transmission->gear = 0;
    }
}

//------------------------------------------------------

//construtores e destrutores da estrura carro e componentes

Headlight* new_headlight () {
    Headlight *newHeadlight = malloc(sizeof(Headlight));

    if (newHeadlight != NULL) {
        newHeadlight->isOn = false;
        newHeadlight->change_state = headlight_switch_state;
    }

    return newHeadlight;
}

Engine* new_engine () {
    Engine *newEngine = malloc(sizeof(Engine));

    if (newEngine != NULL) {
        newEngine->isOn = false;
        newEngine->change_state = engine_change_state;
    }

    return newEngine;
}

Transmission* new_transmission () {
    Transmission *newTransmission = malloc(sizeof(Transmission));

    if (newTransmission != NULL) {
        newTransmission->gear = 0;
        newTransmission->gear_shift = transmission_gear_shift;
    }

    return newTransmission;
}

Car* new_car () {
    Car *newCar = malloc(sizeof(Car));

    if (newCar != NULL) {
        //depois disso eu não faço a verificação se esses componentes
        //foram apropriadamente alocados, mas é só para não gastar muito tempo
        //escrevendo o código
        newCar->headlight = new_headlight();
        newCar->engine = new_engine();
        newCar->transmission = new_transmission();
    }

    return newCar;
}

void delete_car (Car *car) {
    free(car->headlight);
    car->headlight = NULL;

    free(car->engine);
    car->engine = NULL;

    free(car->transmission);
    car->transmission = NULL;

    free(car);
}

//---------------------------------------------------------

//funções da fachada carro

void car_start (Car *car) {
    if (car->engine->isOn) {
        printf("o carro já está ligado\n");
        return;
    }

    //daria pra só mudar esses estados diretamente, mas estou
    //utilizando de métodos pra imitar um caso mais realista
    //em que os estados de cada subsistema é mais complexo
    printf("ligando o motor\n");
    car->engine->change_state(car->engine, true);

    printf("ligando o farol\n");
    car->headlight->change_state(car->headlight, true);
}

void car_stop (Car *car) {
    if (!car->engine->isOn) {
        printf("o carro já está desligado\n");
        return;
    }

    if (car->transmission->gear > 0) {
        printf("o carro está com a marcha engatada\n");
        return;
    }

    printf("desligando o farol\n");
    car->headlight->change_state(car->headlight, false);

    printf("desligando o motor\n");
    car->engine->change_state(car->engine, false);
}

void car_accelerate (Car *car) {
    if (!car->engine->isOn) {
        printf("o carro está desligado\n");
        return;
    }

    if (car->transmission->gear == 6) {
        printf("o carro já está na última marcha\n");
        return;
    }

    printf("aumentando a marcha para %d\n", car->transmission->gear + 1);
    car->transmission->gear_shift(car->transmission, RAISE);
}

void car_desaccelerate (Car *car) {
    if (!car->engine->isOn) {
        printf("o carro está desligado\n");
        return;
    }

    if (car->transmission->gear == 0) {
        printf("o carro está no neutro\n");
        return;
    }

    printf("diminuindo a marcha para %d\n", car->transmission->gear - 1);
    car->transmission->gear_shift(car->transmission, LOWER);
}

void car_brake (Car *car) {
    if (!car->engine->isOn) {
        printf("o carro está desligado\n");
        return;
    }

    if (car->transmission->gear == 0) {
        printf("o carro está no neutro\n");
        return;
    }

    printf("parando o carro\n");
    car->transmission->gear_shift(car->transmission, BRAKE);
}

//------------------------
