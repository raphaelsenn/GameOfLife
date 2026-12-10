# Game Of Life

![Game of Life demo](assets/gameoflife.gif)

#### Read more here: [https://en.wikipedia.org/wiki/ConwaysGameOfLife](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life)

### Rules according to Wikipedia

* Any live cell with fewer than two live neighbours dies, as if by underpopulation.
* Any live cell with two or three live neighbours lives on to the next generation.
* Any live cell with more than three live neighbours dies, as if by overpopulation.
* Any dead cell with exactly three live neighbours becomes a live cell, as if by reproduction.

Read more here: [https://en.wikipedia.org/wiki/ConwaysGameOfLifeRules](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life#Rules)


## Dependencies

- C compiler (i.e. clang, or everything that compiles C code)
- Ncurses libary (retro 1990's C libary for terminal plotting)
- Make

### Install ncurses

#### Linux (i.e. debian based)

```concole
sudo apt update
sudo apt install libncurses-dev
```

#### MacOS (apple sillicon)

```bash
brew install ncurses
```

## Usage

### Using Makefile:

```bash
make
make run
```

### Compiling and linking by hand:

```bash
# Compile
clang -c ./src/game.c
clang -c ./src/grid.c
clang -c ./src/terminal.c
clang -c ./src/main.c

# Link
clang -o main game.o grid.o terminal.o main.o -lncurses

# Execute :D
./main
```

### Commands in the Game

* Press 'q' to quit
* Press 'SPACE' to pause the game
* Press 'r' to create random cells
* Press 'i' to increase game speed
* Press 'd' to decrease game speed