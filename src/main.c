#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#include "main.h"
#include "mouse_action.h"
#include "point.h"
#include "state.h"

Point lastPoint = {0, 0};
State state = {};

int main() {
  if (init()) {
    return 1;
  }

  int ch;

  draw_state(&state);

  do {
    ch = getch();
    if (ch == KEY_MOUSE) {
      mouse();
    }
  } while (ch != 'q');

  endwin();

  return 0;
}

int init() {
  setenv("TERM", "xterm-1002", 1);

  initscr();
  cbreak();
  noecho();
  curs_set(0);

  keypad(stdscr, TRUE);

  if (has_mouse()) {
    endwin();
    fprintf(stderr, "this file needs a terminal that has mouse support\n");
    return 1;
  }

  mousemask(BUTTON1_PRESSED | BUTTON1_RELEASED | REPORT_MOUSE_POSITION, NULL);
  return 0;
}
