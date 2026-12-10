#include "../include/terminal.h"
#include <stdio.h>
#include <string.h>
#include <ncurses.h>

void init_terminal() {
  // Starting ncurses
  // Read more here:
  // https://openbookproject.net/thinkcs/cpp/resources/ncurses_cheatsheet.html
  initscr();
  curs_set(false);
  noecho();
  nodelay(stdscr, true);
  keypad(stdscr, true);
  
  // Initialize colors
  // Read more about colors here:
  // https://www.linuxjournal.com/content/about-ncurses-colors-0
  start_color();
  // Dead cell color
  init_pair(1, COLOR_BLACK, COLOR_BLACK);
  // Living cell color
  init_pair(2, COLOR_WHITE, COLOR_WHITE);
  // Text color 
  init_pair(3, COLOR_GREEN, COLOR_BLACK);
}

void destroy_terminal() {
  // Closing ncurses
  endwin();
}

void terminal_draw_pixel(int row, int col, int color) {
  attron(COLOR_PAIR(color)); 
  mvprintw(row, 2 * col, "  ");
  attroff(COLOR_PAIR(color)); 
}

void terminal_draw_text(int row, int col, int color, const char* text) {
  attron(COLOR_PAIR(color));
  mvprintw(row, col, "%s", text);
  attroff(COLOR_PAIR(color));
}

void terminal_draw_game_stats(Game* game) {
  char generation[64];
  char generations_per_second[64];
  char living_cells[64];

  snprintf(generation, sizeof generation, "Generation: %d", game->generation);
  snprintf(generations_per_second, sizeof generations_per_second, "Generations per second: %d", game->generations_per_second);
  snprintf(living_cells, sizeof living_cells, "Living cells: %d", game->grid->num_cells_alive);

  terminal_draw_text(0, 0, 3, generation);
  terminal_draw_text(1, 0, 3, generations_per_second);
  terminal_draw_text(2, 0, 3, living_cells);
}

void terminal_draw_game(Game* game) {
  for (int row = 0; row < game->grid->rows; row++) {
    for (int col = 0; col < game->grid->cols; col++) {
      bool cell_alive = get_cell(game->grid, row, col);
      if (cell_alive) {
        terminal_draw_pixel(row, col, 2);
      } else {
        terminal_draw_pixel(row, col, 1);
      }
    }
  }
  terminal_draw_game_stats(game);
}

Command terminal_read_command() {
  Command cmd;
  switch (getch()) {                            // ASCII mappings
    case 27: cmd = CMD_QUIT; break;             // 'ESC' 
    case 32: cmd = CMD_TOGGLE_PAUSE; break;     // 'SPACE'
    case 99: cmd = CMD_CLEAR; break;            // 'c'
    case 100: cmd = CMD_DECREASE_SPEED; break;  // 'd'
    case 105: cmd = CMD_INCREASE_SPEED; break;  // 'i'
    case 113: cmd = CMD_QUIT; break;            // 'q'
    case 114: cmd = CMD_RANDOMIZE; break;       // 'r'
    default: cmd = CMD_NONE; break;
  }
  return cmd;
}

int terminal_rows() {
  return LINES;
}

int terminal_cols() {
  return COLS / 2;
}