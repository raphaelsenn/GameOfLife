#ifndef GRID_H_
#define GRID_H_

#include <stdbool.h>
#include <stdlib.h>

#define MAX_ROWS 256
#define MAX_COLS 512

#define RANDOM_CELL() (bool)(rand() % 2)

typedef struct {
  int rows, cols;
  int num_cells_alive;
  bool* cells;
  bool* next;
} Grid;

Grid* init_grid(int rows, int cols);
void destroy_grid(Grid* grid);

void zero_grid(Grid* grid);
void random_grid(Grid* grid);

bool get_cell(Grid* grid, const int row, const int col);
void set_cell(Grid* grid, const int row, const int col, bool value);
void set_next_cell(Grid* grid, const int row, const int col, bool value);
int num_living_neighbours(Grid* grid, int row, int col);

#endif // GRID_H_