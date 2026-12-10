#include "./terminal.h"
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

void draw_pixel(int row, int col, int color) {
  attron(COLOR_PAIR(color)); 
  mvprintw(row, 2 * col, "  ");
  attroff(COLOR_PAIR(color)); 
}

void draw_text(int row, int col, int color,  char* text) {
  attron(COLOR_PAIR(color));
  mvprintw(row, col, text);
  attroff(COLOR_PAIR(color));
}

void draw_game(Game* game) {
  for (int row = 0; row < game->grid->rows; row++) {
    for (int col = 0; col < game->grid->cols; col++) {
      bool cell_alive = get_cell(game->grid, row, col);
      if (cell_alive) {
        draw_pixel(row, col, 2);
      } else {
        draw_pixel(row, col, 1);
      }
    }
  }
}

int read_key() {
  int key = getch();
  return key;
}

int terminal_rows() {
  return LINES;
}

int terminal_cols() {
  return COLS / 2;
}