#include "./terminal.h"
#include "./game.h"

int main() {
  init_terminal();
  Game* game = init_game(terminal_rows(), terminal_cols());
 
  while (game->is_running) {
    handle_input(game, read_key()); 
    if (!game->is_paused) {
      update(game);
    }
    draw_game(game);
  }

  destroy_terminal();
  destroy_game(game);
}
