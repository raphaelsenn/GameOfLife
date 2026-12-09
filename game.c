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
  
  for (size_t i = 0; i < rows * cols; i++) {
    grid->cells[i] = false;
    grid->next[i] = false;
  } 
  
  return grid;
}

void destroy_grid(Grid* grid) {
  free(grid->cells);
  free(grid->next);
  free(grid);
}

Game* init_game(int rows, int cols) {
  Game* game = (Game*)malloc(sizeof(Game));
  game->grid = init_grid(rows, cols);
  game->generation = 0;
  return game;
}

void destroy_game(Game* game)  {
  destroy_grid(game->grid);
  free(game);
}

void update(Game* game) {

}