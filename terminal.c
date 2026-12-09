#include "./terminal.h"
#include <ncurses.h>

void init_terminal() {
  // Starting ncurses 
  initscr();
  curs_set(false);
  noecho();
  nodelay(stdscr, true);
  keypad(stdscr, true);
  
  // Initialize colors
  // Read more about colors here:
  // https://www.linuxjournal.com/content/about-ncurses-colors-0
  start_color();
  init_pair(1, COLOR_BLACK, COLOR_BLACK);
  init_pair(2, COLOR_WHITE, COLOR_WHITE);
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
