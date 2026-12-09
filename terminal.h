#ifndef TERMINAL_H_
#define TERMINAL_H_

// Start ncurses and initalizes some colors
void init_terminal();

// Closes ncurses
void destroy_terminal();

void draw_pixel(int row, int col, int color);
void draw_text(int row, int col, int color, char* text);

#endif // TERMINAL_H_