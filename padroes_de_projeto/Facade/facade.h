#pragma once

typedef struct Car Car;

Car* new_car ();
void delete_car (Car *car);

void car_start (Car *car);
void car_stop (Car *car);
void car_accelerate (Car *car);
void car_desaccelerate (Car *car);
void car_brake (Car *car);
