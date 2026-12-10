#include "./game.h"
#include <assert.h>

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

void handle_input(Game* game, Command cmd) {
  switch(cmd) {
    case CMD_QUIT: game->is_running=false; break;
    case CMD_TOGGLE_PAUSE: game->is_paused = !(game->is_paused); break;
    case CMD_RANDOMIZE: random_grid(game->grid); break;
    case CMD_CLEAR: zero_grid(game->grid); break;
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