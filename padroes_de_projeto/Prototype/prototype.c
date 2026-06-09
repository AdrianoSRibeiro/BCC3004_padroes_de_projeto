#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"prototype.h"

//como o exemplo de padrão criacional eu estarei
//recriando o padrão de protótipo/clone

//definindo os dados privados da estrutura robô
struct Robot {
    int serial_number;
    char* name;
};
//---------------------------------------------

//funções que irão compor os métodos da estrutura robô

void robot_beep (Robot *self) {
    printf("%s: 'beep'\n", self->name);
}

void robot_boop (Robot *self) {
    printf("%s: 'boop'\n", self->name);
}

int robot_getSerial_number (Robot *self) {
    return self->serial_number;
}

char* robot_getName (Robot *self) {
    //teoricamente isso irá permitir a alteração
    //do nome, o que viola o princípio de encapsulamento
    //da OOP, mas vou ignorar isso por conta disso ser um exemplo
    return self->name;
}

Robot* robot_clone (Robot *self) {
    //e essa é a própria função de clone que o padrão de projeto de clone revolve
    //sobre, que trabalha sobre o conceito de ao invés de copiar um objeto de fora
    //enquanto você não tem acesso aos elementos privados da classe, você chama uma
    //função que o próprio objeto cria uma cópia de sí mesmo, evitando que seje
    //criada uma cópia incompleta de sí mesma 
    struct Robot *clone = malloc(sizeof(struct Robot));

    if (clone != NULL) {
        clone->name = strdup(self->name);
        clone->serial_number = self->serial_number;
    }

    return clone;
}

//----------------------------------------------------

Robot* new_robot (int serial_number, char* name) {
    struct Robot *newRobot = malloc(sizeof(struct Robot));

    //inicializando as variáveis,
    //coloquei um if para o caso de ter ocorrido um erro
    //ao alocar a memória
    if (newRobot != NULL) {
        newRobot->name = strdup(name);
        newRobot->serial_number = serial_number;
    }

    return newRobot;
}

void delete_robot (Robot *self) {
    if (self->name != NULL) {
        free(self->name);
    }
    free(self);
}
