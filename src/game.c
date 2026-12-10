#include "../include/game.h"
#include <unistd.h>

Game* init_game(int rows, int cols) {
  Game* game = (Game*)malloc(sizeof(Game));
  game->grid = init_grid(rows, cols);
  game->generation = 0;
  game->generations_per_second = 3;
  game->is_paused=true;
  game->is_running=true; 
  return game;
}

void destroy_game(Game* game)  {
  destroy_grid(game->grid);
  free(game);
}

void reset_game(Game* game) {
  game->generation = 0;
  game->generations_per_second = 3;
  game->is_paused=true;
  game->is_running=true; 
}

void game_apply_command(Game* game, Command cmd) {
  switch(cmd) {
    case CMD_QUIT:
      game->is_running=false;
      break;
    case CMD_TOGGLE_PAUSE:
      game->is_paused = !(game->is_paused); 
      break;
    case CMD_RANDOMIZE: 
      random_grid(game->grid);
      reset_game(game); 
      break;
    case CMD_CLEAR: 
      zero_grid(game->grid);
      reset_game(game); 
      break;
    case CMD_INCREASE_SPEED: 
      game->generations_per_second++; 
      break;
    case CMD_DECREASE_SPEED: 
      game->generations_per_second = MAX(game->generations_per_second - 1, 1);
      break;
    default:
      break;
  }
}

void game_update(Game* game) {
  int living_cells = 0;
  for (int row = 0; row < game->grid->rows; row++) {
    for (int col = 0; col < game->grid->cols; col++) {
      // Get current cell state
      bool cell_alive = get_cell(game->grid, row, col);

      // Get number of living neighbours of current cell
      int num_alive = num_living_neighbours(game->grid, row, col);

      // Read more about the update rules here:
      // https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life#Rules 

      // Any live cell with fewer than two live neighbours dies, as if by underpopulation. 
      if (cell_alive && num_alive < 2) {
        set_next_cell(game->grid, row, col, false);
      }
      // Any live cell with two or three live neighbours lives on to the next generation. 
      else if (cell_alive && (num_alive == 2 || num_alive == 3)) {
        set_next_cell(game->grid, row, col, true);
      }
      // Any live cell with more than three live neighbours dies, as if by overpopulation.
      else if (cell_alive && num_alive > 3) {
        set_next_cell(game->grid, row, col, false); 
      }       
      // Any dead cell with exactly three live neighbours becomes a live cell, as if by reproduction.
      else if (!cell_alive && num_alive == 3) {
        set_next_cell(game->grid, row, col, true);
      }
      // Otherwise the cell stays as it is.
      else {
        set_next_cell(game->grid, row, col, cell_alive);
      }

      // Count living cells of the next generation
      living_cells += (int)game->grid->next[col + row * game->grid->cols];
    }
  }

  // Swap cells and next pointers
  bool* tmp = game->grid->cells;
  game->grid->cells = game->grid->next;
  game->grid->next = tmp;

  // Update number of generation
  game->generation += 1;
  game->grid->num_cells_alive = living_cells;

  // Wait w.r.t. generations per second
  // usleep in microseconds 
  float sleep_time = MICROSEC_TO_SEC * (1.0 / (float)game->generations_per_second);
  usleep(sleep_time);
}