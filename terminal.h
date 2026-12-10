#ifndef TERMINAL_H_
#define TERMINAL_H_

#include "./game.h"

// Start ncurses and initalizes some colors.
void init_terminal();

// Closes ncurses.
void destroy_terminal();

// Drawing onto the terminal.
void draw_pixel(int row, int col, int color);
void draw_text(int row, int col, int color, char* text);
void draw_game(Game* game);

// Reading keyboard input.
Command read_key();

// Some getters
int terminal_rows();
int terminal_cols();

#endif // TERMINAL_H_