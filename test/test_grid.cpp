#include <gtest/gtest.h>

// Following https://notes.eatonphil.com/unit-testing-c-code-with-gtest.html

extern "C" {
#include "../include/grid.h"
}

TEST(TestGrid, TestInit) {
  Grid* grid = init_grid(4, 5);
  ASSERT_NE(grid, nullptr);
  ASSERT_EQ(grid->rows, 4);
  ASSERT_EQ(grid->cols, 5);
  ASSERT_EQ(grid->num_cells_alive, 0);
  destroy_grid(grid);
}

TEST(TestGrid, TestStartsEmpty) {
  Grid* grid = init_grid(3, 3);
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      ASSERT_EQ(get_cell(grid, row, col), false);
    }
  }
  destroy_grid(grid);
}

TEST(TestGrid, TestSetAndGetCell) {
  Grid* grid = init_grid(3, 3);
  set_cell(grid, 1, 2, true);
  ASSERT_EQ(get_cell(grid, 1, 2), true);
  ASSERT_EQ(get_cell(grid, 2, 1), false);
  destroy_grid(grid);
}

TEST(TestGrid, TestZeroGrid) {
  Grid* grid = init_grid(3, 3);
  set_cell(grid, 0, 0, true);
  zero_grid(grid);
  ASSERT_EQ(get_cell(grid, 0, 0), false);
  ASSERT_EQ(grid->num_cells_alive, 0);
  destroy_grid(grid);
}

TEST(TestGrid, TestNeighboursAllAround) {
  // Middle cell of a full 3x3 grid has 8 neighbours
  Grid* grid = init_grid(3, 3);
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      set_cell(grid, row, col, true);
    }
  }
  ASSERT_EQ(num_living_neighbours(grid, 1, 1), 8);
  destroy_grid(grid);
}

TEST(TestGrid, TestNeighboursAtCorner) {
  // Corner cell of a full 3x3 grid has only 3 neighbours (no wrap-around)
  Grid* grid = init_grid(3, 3);
  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      set_cell(grid, row, col, true);
    }
  }
  ASSERT_EQ(num_living_neighbours(grid, 0, 0), 3);
  destroy_grid(grid);
}

TEST(TestGrid, TestCellDoesNotCountItself) {
  Grid* grid = init_grid(3, 3);
  set_cell(grid, 1, 1, true);
  ASSERT_EQ(num_living_neighbours(grid, 1, 1), 0);
  destroy_grid(grid);
}
