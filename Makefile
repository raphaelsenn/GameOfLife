.SUFFIXES:
.PHONY: clean compile main run

CXX17 = clang++ -std=c++17
CC = clang
LIBS = -lncurses

compile: clean main run

grid.o : grid.c
	$(CC) -c grid.c

game.o : game.c
	$(CC) -c game.c

terminal.o : terminal.c
	$(CC) -c terminal.c

main.o : main.c
	$(CC) -c main.c

main: main.o game.o terminal.o grid.o
	$(CC) -o main main.o game.o terminal.o grid.o $(LIBS)

run:
	./main

clean:
	rm -f *.o main