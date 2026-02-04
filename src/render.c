#define _POSIX_C_SOURCE 199309L
#define _DEFAULT_SOURCE
#include "../include/render.h"
#include "utils.h"

#include <math.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define CUBE_EDGE_CHAR ('*')

static void draw_edge(Vector2D *a, Vector2D *b) {

  int x1 = (int)roundf(a->x);
  int y1 = (int)roundf(a->y);
  int x2 = (int)roundf(b->x);
  int y2 = (int)roundf(b->y);

  const int delta_x = abs(x2 - x1);
  const int delta_y = abs(y2 - y1);
  const int sign_x = x1 < x2 ? 1 : -1;
  const int sign_y = y1 < y2 ? 1 : -1;

  int error = delta_x - delta_y;
  mvaddch(y2, x2, CUBE_EDGE_CHAR);

  while (x1 != x2 || y1 != y2) {

    mvaddch(y1, x1, CUBE_EDGE_CHAR);
    int double_error = error * 2;

    if (double_error > -delta_y) {
      error -= delta_y;
      x1 += sign_x;
    }

    if (double_error < delta_x) {
      error += delta_x;
      y1 += sign_y;
    }
  }
}

static char get_shading_char(float light_intencity) {
  const char *ramp = ",:-;=+*#%@";
  int ramp_size = 10;
  if (light_intencity <= 0)
    return '.';

  int index = (int)(light_intencity * (ramp_size - 1));

  return ramp[index];
}

static void draw_face(Face f, Vector2D *normal_buffer, float illum_intensity) {

  int begin_y = get_min_y_coord(f.indices, normal_buffer);
  int end_y = get_max_y_coord(f.indices, normal_buffer);

  for (int y = begin_y; y <= end_y; ++y) {
    float intersections[2];
    int count = 0;

    for (int j = 0; j < 4; ++j) {

      int k = (j + 1) % 4;

      float y_start = normal_buffer[f.indices[j]].y;
      float y_end = normal_buffer[f.indices[k]].y;

      float x_start = normal_buffer[f.indices[j]].x;
      float x_end = normal_buffer[f.indices[k]].x;

      if (y_start == y_end) {
        continue;
      }

      if ((y_start <= y && y < y_end) || (y_start > y && y >= y_end)) {
        intersections[count++] =
            ((y - y_end) * (x_end - x_start)) / (y_end - y_start) + x_end;
      }
    }

    if (count >= 2) {
      int x_1 = 0;
      int x_2 = 0;
      if (intersections[0] <= intersections[1]) {
        x_1 = intersections[0];
        x_2 = intersections[1];
      } else {
        x_1 = intersections[1];
        x_2 = intersections[0];
      }

      for (int i = x_1; i <= x_2; ++i) {
        char shading_char = get_shading_char(illum_intensity);
        mvaddch(y, i, shading_char);
      }
    }
  }
}

#if 0
static void render_verts(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    mvaddch(s->normal_buffer[i].y, s->normal_buffer[i].x, '#');
  }
}
#endif

static void render_edges(Scene *s) {
  for (int i = 0; i < CUBE_EDGE_NUM; ++i) {
    Vector2D p1 = s->normal_buffer[s->cube->edges[i].v_begin];
    Vector2D p2 = s->normal_buffer[s->cube->edges[i].v_end];
    draw_edge(&p1, &p2);
  }
}

static void get_face_normal(Face *f, Vector3D transform_buffer[],
                            Vector3D *face_normal) {

  Vector3D cross_vec = {};
  Vector3D normalized_cross = {};

  Vector3D vert1 = transform_buffer[f->indices[0]];
  Vector3D vert2 = transform_buffer[f->indices[1]];
  Vector3D vert3 = transform_buffer[f->indices[2]];

  Vector3D vec1 = {vert2.x - vert1.x, vert2.y - vert1.y, vert2.z - vert1.z};
  Vector3D vec2 = {vert3.x - vert2.x, vert3.y - vert2.y, vert3.z - vert2.z};

  get_cross_prod(vec1, vec2, &cross_vec);
  normalize_vec(cross_vec, &normalized_cross);

  face_normal->x = normalized_cross.x;
  face_normal->y = normalized_cross.y;
  face_normal->z = normalized_cross.z;
}

static void define_visible_faces(Scene *s) {

  for (int i = 0; i < CUBE_FACES_NUM; ++i) {

    Vector3D face_normal = {};
    get_face_normal(&s->cube->faces[i], s->transform_buffer, &face_normal);

    if (face_normal.z > 0.f) {
      s->cube->faces[i].is_visible = true;
      s->cube->faces[i].avg_z =
          (s->transform_buffer[s->cube->faces[i].indices[0]].z +
           s->transform_buffer[s->cube->faces[i].indices[1]].z +
           s->transform_buffer[s->cube->faces[i].indices[2]].z +
           s->transform_buffer[s->cube->faces[i].indices[3]].z) /
          4.f;

      s->cube->faces[i].illum_intensity = get_dot_prod(face_normal, s->light);

    } else {
      s->cube->faces[i].is_visible = false;
    }
  }
}

static void draw_faces(Scene *s) {

  for (int i = 0; i < CUBE_FACES_NUM; ++i) {
    if (s->cube->faces[i].is_visible) {
      draw_face(s->cube->faces[i], s->normal_buffer,
                s->cube->faces[i].illum_intensity);
    }
  }
}

static int cmpzvert(const void *f1, const void *f2) {

  const float z1 = ((const Face *)f1)->avg_z;
  const float z2 = ((const Face *)f2)->avg_z;

  if (z1 > z2)
    return 1;
  if (z1 < z2)
    return -1;

  return 0;
}

static void render_faces(Scene *s) {

  define_visible_faces(s);

  // Sort the faces from closest to furthest
  qsort(s->cube->faces, CUBE_FACES_NUM, sizeof(Face), cmpzvert);

  draw_faces(s);
}

static void render_log_menu(Scene *s) {

  mvwprintw(s->log_win, 0, 0, "DT :   %5.3f", s->dt);
  mvwprintw(s->log_win, 1, 0, "FPS:   %5.3f", 1.f / s->dt);
  mvwprintw(s->log_win, 2, 0, "Rot x: %5.3f", s->cube->rotation_speed.x);
  mvwprintw(s->log_win, 3, 0, "Rot y: %5.3f", s->cube->rotation_speed.y);
  mvwprintw(s->log_win, 4, 0, "Rot z: %5.3f", s->cube->rotation_speed.z);
}

void render_frame(Scene *s) {

  struct timespec start_frame_time;
  struct timespec end_frame_time;

  clock_gettime(CLOCK_MONOTONIC, &start_frame_time);

  werase(stdscr);
  werase(s->log_win);

  // Render edges
  if (s->edge_mod) {
    render_edges(s);
  }

  // Render faces
  if (s->face_mod) {
    render_faces(s);
  }

  // Render log menu
  if (s->log_menu) {
    render_log_menu(s);
  }

  usleep(40000);
  clock_gettime(CLOCK_MONOTONIC, &end_frame_time);

  s->dt = (end_frame_time.tv_sec - start_frame_time.tv_sec) +
          (end_frame_time.tv_nsec - start_frame_time.tv_nsec) / 1e9f;

  if (s->dt > 0.1f)
    s->dt = 0.1f;

  wnoutrefresh(stdscr);
  wnoutrefresh(s->log_win);
  doupdate();
}
