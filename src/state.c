#include "state.h"
#include <ncurses.h>

void draw_state(State *s) {
#ifdef DEBUG
  static int count = 0;
#endif
  int y = getmaxy(stdscr) - 1;
  WINDOW *win = derwin(stdscr, 1, 0, y, 0);
  wprintw(win, "%s", tool_to_string_literal(s->tool));
#ifdef DEBUG
  wprintw(win, "\tframes:%5d", count++);
#endif
  wprintw(win, "\n");
  wnoutrefresh(win);
  delwin(win);
}

char *tool_to_string_literal(enum Tool tool) {
  switch (tool) {
  case TOOL_DRAW:
    return "draw  ";
  case TOOL_SQUARE:
    return "square";
  }
}
