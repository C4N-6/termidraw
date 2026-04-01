#pragma once
#include <ncurses.h>

void mouse();
void draw_mouse_action(const MEVENT *mouse_event);
void square_mouse_action(const MEVENT *mouse_event);
