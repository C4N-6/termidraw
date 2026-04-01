#include "mouse_action.h"
#include "main.h"
#include "state.h"
#include <ncurses.h>

void mouse() {
  MEVENT mouse;
  getmouse(&mouse);
  switch (state.tool) {
  case TOOL_DRAW:
    draw_mouse_action(&mouse);
    break;
  case TOOL_SQUARE:
    square_mouse_action(&mouse);
    break;
  }
  draw_state(&state);
  doupdate();
}

void draw_mouse_action(const MEVENT *mouse_event) {
  if (mouse_event->bstate & BUTTON1_PRESSED) {
    mvaddch(mouse_event->y, mouse_event->x, DRAW_CHAR);
    lastPoint = (Point){mouse_event->x, mouse_event->y};
    wnoutrefresh(stdscr);
  } else {
    Point curr = {mouse_event->x, mouse_event->y};
    draw_line(lastPoint, curr);
    lastPoint = curr;
  }
}
void square_mouse_action(const MEVENT *mouse_event) {}
