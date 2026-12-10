#include "./game.h"
#include <assert.h>

Grid* init_grid(int rows, int cols) {
  Grid* grid = (Grid*)malloc(sizeof(Grid));
  assert((0 < rows && 0 < cols) && (rows <= MAX_ROWS && cols <= MAX_COLS));
  grid->rows = rows;
  grid->cols = cols;
  grid->cells = (bool*)malloc(rows * cols * sizeof(bool));
  grid->next = (bool*)malloc(rows * cols * sizeof(bool));
  grid->num_cells_alive = 0;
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

uint32_t num_living_neighbours(Grid* grid, int row, int col) {
  uint32_t living_neighbours; 
  for (int row_ = row - 1; row_ <= row + 1; row_++) {
    for (int col_ = col - 1; col_ <= col + 1; col_++) {
      living_neighbours += (uint32_t)get_cell(grid, row_, col_);
    }
  }
  return living_neighbours;
}

Game* init_game(int rows, int cols) {
  Game* game = (Game*)malloc(sizeof(Game));
  game->grid = init_grid(rows, cols);
  game->generation = 0;
  game->is_paused=false;
  game->is_running=true; 
  return game;
}

void destroy_game(Game* game)  {
  destroy_grid(game->grid);
  free(game);
}

void handle_input(Game* game, int key) {
  switch(key) {
    case 113: game->is_running=false; break;
    case 32: game->is_paused = !(game->is_paused); break;
    case 114: random_grid(game->grid); break;
    case 63: zero_grid(game->grid); break;
  }
}

void update(Game* game) {
  for (int row = 0; row < game->grid->rows; row++) {
    for (int col = 0; col < game->grid->cols; col++) {
      uint32_t living_neighbors = num_living_neighbours(game->grid, row, col);
      bool cell_alive = get_cell(game->grid, row, col);
      // Any live cell with fewer than two live neighbours dies, as if by underpopulation. 
      if (cell_alive && living_neighbors < 2) {
        game->grid->next[col + row * game->grid->cols] = false;
      } 
      // Any live cell with two or three live neighbours lives on to the next generation. 
      else if ((cell_alive && living_neighbors == 2) || (cell_alive && living_neighbors == 3)) {
        game->grid->next[col + row * game->grid->cols] = true;
      }
      // Any live cell with more than three live neighbours dies, as if by overpopulation.
      else if (cell_alive && living_neighbors > 3) {
        game->grid->next[col + row * game->grid->cols] = false;
      }       
      // Any dead cell with exactly three live neighbours becomes a live cell, as if by reproduction.
      else if (!cell_alive && living_neighbors == 3) {
        game->grid->next[col + row * game->grid->cols] = true;
        
      }
      else {
        game->grid->next[col + row * game->grid->cols] = cell_alive;

      }

    }
  }
  // Swap cells and next pointers
  bool* tmp = game->grid->cells;
  game->grid->cells = game->grid->next;
  game->grid->next = tmp;
}