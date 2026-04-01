#include "point.h"

#include <ncurses.h>
#include <stdlib.h>

#include "main.h"

void draw_line(Point p1, Point p2) {
  int dx = abs(p2.x - p1.x);
  int dy = -abs(p2.y - p1.y);
  int sx = p1.x < p2.x ? 1 : -1;
  int sy = p1.y < p2.y ? 1 : -1;
  int err = dx + dy;

  while (1) {
    mvaddch(p1.y, p1.x, DRAW_CHAR); // Draw the "pixel"
    if (p1.x == p2.x && p1.y == p2.y)
      break;
    int e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      p1.x += sx;
    }
    if (e2 <= dx) {
      err += dx;
      p1.y += sy;
    }
  }
  wnoutrefresh(stdscr);
}
