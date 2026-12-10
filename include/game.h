#ifndef GAME_H_
#define GAME_H_

#include "./grid.h"
#include <stdbool.h>

#define MAX_ROWS 256
#define MAX_COLS 512
#define MICROSEC_TO_SEC 1000000.0f

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef enum {
  CMD_NONE = 0,
  CMD_QUIT,
  CMD_TOGGLE_PAUSE,
  CMD_RANDOMIZE,
  CMD_CLEAR,
  CMD_RESET,
  CMD_INCREASE_SPEED,
  CMD_DECREASE_SPEED,
} Command;

typedef struct {
  Grid* grid;
  int generation;
  int generations_per_second;
  bool is_paused;
  bool is_running;
} Game;

Game* init_game(int rows, int cols);
void destroy_game(Game* game);
void reset_game(Game* game);

void game_apply_command(Game* game, Command cmd);
void game_update(Game* game);

#endif // GAME_H_