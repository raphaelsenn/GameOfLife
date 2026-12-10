#ifndef GAME_H_
#define GAME_H_

#include <stdlib.h>
#include <stdbool.h>

#define MAX_ROWS 256
#define MAX_COLS 512

#define BERNOULLI() (bool)(rand() % 2)

typedef struct {
  int rows, cols;
  bool* cells;
  bool* next;
  u_int32_t num_cells_alive;
} Grid;

Grid* init_grid(int rows, int cols);
void destroy_grid(Grid* grid);
void zero_grid(Grid* grid);
void random_grid(Grid* grid);

bool get_cell(Grid* grid, const int row, const int col);
u_int32_t num_living_neighbours(Grid* grid, int row, int col);


typedef struct {
  Grid* grid;
  u_int32_t generation;
  bool is_paused;
  bool is_running;
} Game;

Game* init_game(int rows, int cols);
void destroy_game(Game* game);

void handle_input(Game* game, int key);
void update(Game* game);

#endif // GAME_H_