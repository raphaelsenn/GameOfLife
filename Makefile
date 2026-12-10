.SUFFIXES:
.PHONY:

CXX = clang

compile: clean main run

game.o : game.c
	$(CXX) -c game.c

terminal.o : terminal.c
	$(CXX) -c terminal.c

main.o : main.c
	$(CXX) -c main.c

main: main.o game.o terminal.o
	$(CXX) -o main main.o game.o terminal.o -lncurses

run:
	./main

clean:
	rm -f *.o main