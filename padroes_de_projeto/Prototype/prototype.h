#pragma once

//a definição de Robot daí está no prototype.c,
//isso evita que os campos privados da estrutura
//sejem acessados de fora do próprio objeto
typedef struct Robot Robot;

void robot_beep (Robot *self);
void robot_boop (Robot *self);
int robot_getSerial_number (Robot *self);
char* robot_getName (Robot *self);
Robot* robot_clone (Robot *self);

Robot* new_robot (int serial_number, char* name);

void delete_robot (Robot *self);

