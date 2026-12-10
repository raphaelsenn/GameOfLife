#include "./terminal.h"
#include "./game.h"

int main() {
  init_terminal();
  Game* game = init_game(terminal_rows(), terminal_cols());
 
  while (game->is_running) {
    game_apply_command(game, terminal_read_command()); 
    if (!game->is_paused) {
      game_update(game);
    }
    terminal_draw_game(game);
  }

  destroy_terminal();
  destroy_game(game);
}
