CC = gcc

prototype:
	gcc -c Prototype/prototype.c
	gcc -c Prototype/prototype_main.c
	gcc -o prototype prototype.o prototype_main.o
	rm prototype.o
	rm prototype_main.o

facade:
	gcc -c Facade/facade.c
	gcc -c Facade/facade_main.c
	gcc -o facade facade.o facade_main.o
	rm facade.o
	rm facade_main.o

state:
	gcc -c State/state.c
	gcc -c State/state_main.c
	gcc -o state state.o state_main.o -lm
	rm state.o
	rm state_main.o
