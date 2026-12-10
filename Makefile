.SUFFIXES:
.PHONY: clean compile main run test

SRC_DIR := ./src
BUILD_DIR := ./build

CXX17 = clang++ -std=c++17
CC = clang
LIBS = -lncurses
GTEST = $(shell brew --prefix googletest)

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

test: game.o grid.o
	$(CXX17) -I$(GTEST)/include test/*.cpp game.o grid.o -L$(GTEST)/lib -lgtest -o test_runner
	./test_runner

clean:
	rm -f *.o main test_runner