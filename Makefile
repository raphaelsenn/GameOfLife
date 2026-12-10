.SUFFIXES:
.PHONY: clean compile main run

SRC_DIR := ./src
BUILD_DIR := ./build

CXX17 = clang++ -std=c++17
CC = clang
LIBS = -lncurses

compile: clean main run

grid.o : $(SRC_DIR)/grid.c
	$(CC) -c $<

game.o : $(SRC_DIR)/game.c
	$(CC) -c $<

terminal.o : $(SRC_DIR)/terminal.c
	$(CC) -c $<

main.o : $(SRC_DIR)/main.c
	$(CC) -c $<

main: main.o game.o terminal.o grid.o
	$(CC) -o main main.o game.o terminal.o grid.o $(LIBS)

run:
	./main

clean:
	rm -f *.o main