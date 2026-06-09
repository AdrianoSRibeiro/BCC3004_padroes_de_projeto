#include<stdio.h>
#include<string.h>
#include"prototype.h"

int main () {
    printf("começando o programa\n");

    printf("criando Optimus Prime\n");
    Robot* robot1 = new_robot(123, "Optimus Prime");

    printf("%s (número de série: %d) irá realizar uma ação:\n", robot_getName(robot1), robot_getSerial_number(robot1));
    robot_beep(robot1);

    printf("clonando Optimus Prime\n");
    Robot *robot2 = robot_clone(robot1);

    printf("clone de %s (número de série: %d) irá realizar uma ação:\n", robot_getName(robot2), robot_getSerial_number(robot2));
    robot_boop(robot2);

    printf("mudando nome do clone\n");
    strncpy(robot_getName(robot2), "Megatron", 9);

    printf("%s (número de série: %d) irá realizar uma ação:\n", robot_getName(robot2), robot_getSerial_number(robot2));

    printf("nome do original: %s\n", robot_getName(robot1));

    printf("apagando %s e %s\n", robot_getName(robot1), robot_getName(robot2));
    delete_robot(robot1);
    delete_robot(robot2);

    return 0;
}
