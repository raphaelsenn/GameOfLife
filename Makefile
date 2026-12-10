.SUFFIXES:
.PHONY: all run test clean

CC := clang
CXX := clang++ -std=c++17
CFLAGS := -Wall -MMD -MP
GTEST := $(shell brew --prefix googletest)

OBJS := $(patsubst src/%.c,build/%.o,$(wildcard src/*.c))
LIB  := $(filter-out build/main.o,$(OBJS))

all: build/main

build/main: $(OBJS)
	$(CC) $^ -o $@ -lncurses

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

build/test_runner: tests/*.cpp build/game.o build/grid.o
	$(CXX) -I$(GTEST)/include -Isrc $^ -L$(GTEST)/lib -lgtest -o $@

run: build/main
	./$<

test: build/test_runner
	./$<

clean:
	rm -rf build

-include $(OBJS:.o=.d)