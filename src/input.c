#include "../include/input.h"
#include "../include/transform.h"
#include "utils.h"
#include <ncurses.h>

bool process_user_input(Scene *s) {

  int user_input = getch();

  switch (user_input) {

  case 'q':
  case 'Q':
    return false;

  case 'e':
  case 'E':
    s->edge_mod = !s->edge_mod;
    break;

  case 'i':
  case 'I':
    s->log_menu = !s->log_menu;
    break;

  case 'a':
  case 'A':
    scale_rotation_speed(&s->cube->rotation_speed, 0.8f);
    break;

  case 'd':
  case 'D':
    scale_rotation_speed(&s->cube->rotation_speed, 1.2f);
    break;

  case '+':
    scale_ortho_projection(s, 1.2f);
    scale_persp_projection(s, 0.8f);
    break;

  case '-':
    scale_ortho_projection(s, 0.8f);
    scale_persp_projection(s, 1.2f);
    break;

  case 'f':
  case 'F':
    s->face_mod = !s->face_mod;
    break;

  case KEY_RESIZE:
    s->width = COLS;
    s->height = LINES;
    break;

  case 'o':
  case 'O':
    s->calculate_projection = ortho_projection;
    break;

  case 'p':
  case 'P':
    s->calculate_projection = persp_projection;
    break;
  }

  return true;
}
