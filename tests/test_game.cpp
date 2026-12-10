#include <gtest/gtest.h>

// Following Unit testing C code with gtest
// https://notes.eatonphil.com/unit-testing-c-code-with-gtest.html

extern "C" {
#include "../include/game.h"
}

TEST(TestGame, TestInit) {
  Game* game = init_game(3, 3);
  ASSERT_NE(game, nullptr);
  ASSERT_EQ(game->generation, 0);
  ASSERT_EQ(game->generations_per_second, 3);
  ASSERT_EQ(game->is_paused, true);
  ASSERT_EQ(game->is_running, true);
  destroy_game(game);
}

TEST(TestGame, TestQuitCommand) {
  Game* game = init_game(3, 3);
  game_apply_command(game, CMD_QUIT);
  ASSERT_EQ(game->is_running, false);
  destroy_game(game);
}

TEST(TestGame, TestTogglePause) {
  Game* game = init_game(3, 3);
  game_apply_command(game, CMD_TOGGLE_PAUSE);
  ASSERT_EQ(game->is_paused, false);
  game_apply_command(game, CMD_TOGGLE_PAUSE);
  ASSERT_EQ(game->is_paused, true);
  destroy_game(game);
}

TEST(TestGame, TestSpeedNeverBelowOne) {
  Game* game = init_game(3, 3);
  for (int i = 0; i < 10; i++) {
    game_apply_command(game, CMD_DECREASE_SPEED);
  }
  ASSERT_EQ(game->generations_per_second, 1);
  destroy_game(game);
}

TEST(TestGame, TestLonelyCellDies) {
  Game* game = init_game(3, 3);
  set_cell(game->grid, 1, 1, true);
  game_update(game);
  ASSERT_EQ(get_cell(game->grid, 1, 1), false);
  ASSERT_EQ(game->generation, 1);
  destroy_game(game);
}

TEST(TestGame, TestBlinkerFlips) {
  // A horizontal line of 3 cells turns into a vertical line
  Game* game = init_game(3, 3);
  set_cell(game->grid, 1, 0, true);
  set_cell(game->grid, 1, 1, true);
  set_cell(game->grid, 1, 2, true);

  game_update(game);

  ASSERT_EQ(get_cell(game->grid, 0, 1), true);
  ASSERT_EQ(get_cell(game->grid, 1, 1), true);
  ASSERT_EQ(get_cell(game->grid, 2, 1), true);
  ASSERT_EQ(get_cell(game->grid, 1, 0), false);
  ASSERT_EQ(get_cell(game->grid, 1, 2), false);
  ASSERT_EQ(game->grid->num_cells_alive, 3);
  destroy_game(game);
}
