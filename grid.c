#include "./grid.h"
#include <stdbool.h>
#include <assert.h>

Grid* init_grid(int rows, int cols) {
  Grid* grid = (Grid*)malloc(sizeof(Grid));
  assert((0 < rows && 0 < cols) && (rows <= MAX_ROWS && cols <= MAX_COLS));
  grid->rows = rows;
  grid->cols = cols;
  grid->num_cells_alive = 0;
  grid->cells = (bool*)malloc(rows * cols * sizeof(bool));
  grid->next = (bool*)malloc(rows * cols * sizeof(bool));
  zero_grid(grid);
  return grid;
}

void destroy_grid(Grid* grid) {
  free(grid->cells);
  free(grid->next);
  free(grid);
}

void zero_grid(Grid* grid) {
  for (size_t i = 0; i < grid->rows * grid->cols; i++) {
    grid->cells[i] = false;
  } 
}

void random_grid(Grid* grid) {
  for (size_t i = 0; i < grid->rows * grid->cols; i++) {
    grid->cells[i] = BERNOULLI();
  } 
}

bool get_cell(Grid* grid, const int row, const int col) {
  return grid->cells[col + row * grid->cols];
}

void set_cell(Grid* grid, const int row, const int col, bool value) {
    grid->cells[col + row * grid->cols] = value;
}

int num_living_neighbours(Grid* grid, int row, int col) {
  int living_neighbours; 
  for (int row_ = row - 1; row_ <= row + 1; row_++) {
    for (int col_ = col - 1; col_ <= col + 1; col_++) {
      living_neighbours += (int)get_cell(grid, row_, col_);
    }
  }
  return living_neighbours;
}
