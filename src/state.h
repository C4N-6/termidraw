#pragma once

enum Tool {
  TOOL_DRAW,
  TOOL_SQUARE,
};

typedef struct {
  enum Tool tool;
} State;

void draw_state(State *s);
char *tool_to_string_literal(enum Tool tool);
