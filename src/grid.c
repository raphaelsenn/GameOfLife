#include "../include/grid.h"
#include <stdbool.h>
#include <assert.h>

Grid* init_grid(int rows, int cols) {
  assert((0 < rows && 0 < cols) && (rows <= MAX_ROWS && cols <= MAX_COLS));
  Grid* grid = (Grid*)malloc(sizeof(Grid));
  if (grid == NULL) {
    return NULL;
  }
  grid->rows = rows;
  grid->cols = cols;
  grid->num_cells_alive = 0;
  grid->cells = (bool*)malloc(rows * cols * sizeof(bool));
  grid->next = (bool*)malloc(rows * cols * sizeof(bool));
  if (grid->cells == NULL || grid->next == NULL) {
    destroy_grid(grid);
    return NULL;
  }
  zero_grid(grid);
  return grid;
}

void destroy_grid(Grid* grid) {
  free(grid->cells);
  free(grid->next);
  free(grid);
}

void zero_grid(Grid* grid) {
  for (int i = 0; i < grid->rows * grid->cols; i++) {
    grid->cells[i] = false;
  }
  grid->num_cells_alive = 0;
}

void random_grid(Grid* grid) {
  grid->num_cells_alive = 0;
  for (int i = 0; i < grid->rows * grid->cols; i++) {
    grid->cells[i] = RANDOM_CELL();
    grid->num_cells_alive += (int)grid->cells[i];
  } 
}

bool get_cell(Grid* grid, const int row, const int col) {
  return grid->cells[col + row * grid->cols];
}

void set_cell(Grid* grid, const int row, const int col, bool value) {
  grid->cells[col + row * grid->cols] = value;
}

void set_next_cell(Grid* grid, const int row, const int col, bool value) {
  grid->next[col + row * grid->cols] = value;
}

int num_living_neighbours(Grid* grid, int row, int col) {
  int living_neighbours = 0;
  for (int r = row - 1; r <= row + 1; r++) {
    for (int c = col - 1; c <= col + 1; c++) {
      // Skip current cell 
      if (r == row && c == col) {
        continue;
      }
      // Skip cells outside the grid boundaries
      if (r < 0 || r >= grid->rows || c < 0 || c >= grid->cols) {
        continue;
      }
      living_neighbours += (int)get_cell(grid, r, c);
    }
  }
  return living_neighbours;
}
