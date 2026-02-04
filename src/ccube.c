#include "../include/input.h"
#include "../include/render.h"
#include "../include/transform.h"
#include "../include/types.h"
#include "utils.h"

#include <getopt.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAJOR_VERSION 1
#define MINOR_VERSION 0

static const char *HELP_TEXT =
    "Usage: ccube [OPTION]...\n"
    "Render an interactive 3D cube in your terminal.\n"
    "\nStartup options:\n"
    "-a, --anim=TYPE    Choose animation style [1, 2, 3, r];\n"
    "-e, --edgemod      Enable wireframe rendering by default;\n"
    "-f, --facemod      Enable solid face rendering by default;\n"
    "-p, --proj=TYPE    Projection type: [(o)rthogonal, (p)erspective];\n"
    "-s, --size=SIZE    Cube size: [(s)mall, (m)edium , (l)arge];\n"
    "-m, --speed=SPEED  Rotation speed(rad/s): [(s)low, (n)ormal, (f)ast];\n"
    "-h  --help         display this help and exit;\n"
    "-v  --version      output version information and exit;\n"
    "\nRuntime controls:\n"
    " q, Q              Quite render;\n"
    " e, E              Toggle edge mode;\n"
    " f, F              Toggle face mode;\n"
    " d, D              Increase rotation speed;\n"
    " a, A              Decrease rotation speed;\n"
    " +                 Increase cube size;\n"
    " -                 Decrease cube size;\n"
    " o, O              Switch to orthogonal projection;\n"
    " p, P              Switch to perspective projection;\n";

// NOTE: vertex position structure
//
//
//  /4___5
// / |   |
// 7_|_6/|
// | 0_|_1
// | / |/
// 3/__2
//

static const Vector3D cube_verts_template[CUBE_EDGE_NUM] = {
    {-1, -1, -1}, {1, -1, -1}, {1, -1, 1}, {-1, -1, 1},
    {-1, 1, -1},  {1, 1, -1},  {1, 1, 1},  {-1, 1, 1}};

static const Edge cube_edges_template[CUBE_EDGE_NUM] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0}, {4, 5}, {5, 6},
    {6, 7}, {7, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};

static const Face cube_faces_template[CUBE_FACES_NUM] = {
    {{0, 1, 2, 3}}, {{6, 5, 4, 7}}, {{7, 4, 0, 3}},
    {{2, 1, 5, 6}}, {{6, 7, 3, 2}}, {{0, 4, 5, 1}}};

struct option long_options[] = {{"anim", required_argument, NULL, 'a'},
                                {"size", required_argument, NULL, 's'},
                                {"edgemod", no_argument, NULL, 'e'},
                                {"facemod", no_argument, NULL, 'f'},
                                {"proj", required_argument, NULL, 'p'},
                                {"speed", required_argument, NULL, 'm'},
                                {"info", no_argument, NULL, 'i'},
                                {"help", no_argument, NULL, 'h'},
                                {"version", no_argument, NULL, 'v'}};

bool parse_options(const struct option *long_options, CubeConfig *conf,
                   int argc, char **argv);
bool validate_conf(CubeConfig *conf);

void set_rotation_speed(EulerAngle *rot_speed, float d_x, float d_y, float d_z);
void init_cube(Cube *c, CubeConfig *conf);
void init_scene(Scene *s, CubeConfig *conf, Cube *c);
void init_ncurses();
void cleanup();
void clear_buffers(Scene *s);

int main(int argc, char **argv) {

  CubeConfig conf = {0};

  if (!parse_options(long_options, &conf, argc, argv)) {
    return EXIT_FAILURE;
  }

  if (!validate_conf(&conf)) {
    return EXIT_FAILURE;
  }

  init_ncurses();

  Cube c = {0};
  Scene s = {0};
  init_cube(&c, &conf);
  init_scene(&s, &conf, &c);

  while (true) {

    if (!process_user_input(&s)) {
      break;
    }

    transform(&s);
    render_frame(&s);
    clear_buffers(&s);
  }

  cleanup();
  return EXIT_SUCCESS;
}

bool parse_options(const struct option *long_options, CubeConfig *conf,
                   int argc, char **argv) {

  int c;

  while ((c = getopt_long(argc, argv, "c:a:s:p:m:efihv", long_options, NULL)) !=
         -1) {
    switch (c) {
    case 'c':
      conf->cflag = true;
      conf->cflag_param = optarg[0];
      break;
    case 'a':
      conf->anim_flag = true;
      conf->anim_flag_param = optarg[0];
      break;
    case 'i':
      conf->info_flag = true;
      break;
    case 's':
      conf->size_flag = true;
      conf->size_flag_param = optarg[0];
      break;
    case 'p':
      conf->proj_flag = true;
      conf->proj_flag_param = optarg[0];
      break;
    case 'e':
      conf->edgemod_flag = true;
      break;
    case 'f':
      conf->facemod_flag = true;
      break;
    case 'm':
      conf->speed_flag = true;
      conf->speed_flag_param = optarg[0];
      break;
    case 'h':
      puts(HELP_TEXT);
      exit(EXIT_SUCCESS);
    case 'v':
      printf("ccube version %d.%d\nWritten by nwpm.\n", MAJOR_VERSION,
             MINOR_VERSION);
      exit(EXIT_SUCCESS);
    case '?':
      fprintf(stderr, "Try --help for more information.\n");
      return false;
    }
  }

  return true;
}

bool validate_conf(CubeConfig *conf) {

  if (conf->size_flag) {
    bool is_correct_param = (conf->size_flag_param == 's') ||
                            (conf->size_flag_param == 'm') ||
                            (conf->size_flag_param == 'l');
    if (!is_correct_param) {
      fprintf(stderr,
              "Error: invalid size %c. Try --help for more information.\n",
              conf->size_flag_param);
      return false;
    }
  }

  if (conf->speed_flag) {
    bool is_correct_param = (conf->speed_flag_param == 's') ||
                            (conf->speed_flag_param == 'n') ||
                            (conf->speed_flag_param == 'f');
    if (!is_correct_param) {
      fprintf(stderr,
              "Error: invalid speed %c. Try --help for more information.\n",
              conf->speed_flag_param);
      return false;
    }
  }

  if (conf->anim_flag) {
    bool is_correct_param =
        (conf->anim_flag_param == '1') || (conf->anim_flag_param == '2') ||
        (conf->anim_flag_param == '3') || (conf->anim_flag_param == 'r');
    if (!is_correct_param) {
      fprintf(stderr,
              "Error: invalid animation %c. Try --help for more information.\n",
              conf->anim_flag_param);
      return false;
    }
  }

  if (conf->proj_flag) {
    bool is_correct_param =
        (conf->proj_flag_param == 'p') || (conf->proj_flag_param == 'o');

    if (!is_correct_param) {
      fprintf(stderr,
              "Error: invalid projection mode %c. Try --help for more "
              "information.\n",
              conf->proj_flag_param);
      return false;
    }
  }

  return true;
}

void init_ncurses() {
  initscr();
  nodelay(stdscr, true);
  curs_set(0);
}

void set_rotation_speed(EulerAngle *rot_speed, float d_x, float d_y,
                        float d_z) {

  rot_speed->x = d_x;
  rot_speed->y = d_y;
  rot_speed->z = d_z;
}

void init_cube(Cube *c, CubeConfig *conf) {

  // Set up cube vertices, edges and faces
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    c->verts[i] = cube_verts_template[i];
  }

  for (int i = 0; i < CUBE_EDGE_NUM; ++i) {
    c->edges[i] = cube_edges_template[i];
  }

  for (int i = 0; i < CUBE_FACES_NUM; ++i) {
    c->faces[i] = cube_faces_template[i];
  }

  // Set up cube animation type
  if (conf->anim_flag) {
    switch (conf->anim_flag_param) {
    case '1':
      set_rotation_speed(&c->rotation_speed, 0.5f, 0.1f, -0.6f);
      break;
    case '2':
      set_rotation_speed(&c->rotation_speed, -0.9f, 0.3f, 0.5f);
      break;
    case '3':
      set_rotation_speed(&c->rotation_speed, 0.4f, -0.8f, 0.2f);
      break;
    case 'r':
      set_rotation_speed(&c->rotation_speed, get_random_float(0.01f, 0.7f),
                         get_random_float(0.01f, 0.7f),
                         get_random_float(0.01f, 0.7f));
      break;
    }
  } else {
    set_rotation_speed(&c->rotation_speed, 0.6f, 0.6f, 0.6f);
  }

  // Set up cube rotation speed
  if (conf->speed_flag) {
    switch (conf->speed_flag_param) {
    case 's':
      scale_rotation_speed(&c->rotation_speed, 0.7f);
      break;
    case 'n':
      break;
    case 'f':
      scale_rotation_speed(&c->rotation_speed, 1.3f);
      break;
    }
  }
}

void init_scene(Scene *s, CubeConfig *conf, Cube *c) {

  // Set up size of scene
  s->width = COLS;
  s->height = LINES;

  // Set up scene cube
  s->cube = c;

  // Set up light point
  s->light.x = 0.0f;
  s->light.y = 0.0f;
  s->light.z = 1.f;

  // Set up log menu
  s->log_win = newwin(5, 30, 0, 0);

  if (conf->info_flag) {
    s->log_menu = true;
  } else {
    s->log_menu = false;
  }

  // Set up face or edge mod
  if (conf->facemod_flag) {
    s->face_mod = true;
  } else {
    s->edge_mod = true;
  }

  // Set up delta time
  s->dt = 0.016f;

  // Set up projection mode
  if (conf->proj_flag) {
    switch (conf->proj_flag_param) {
    case 'p':
      s->calculate_projection = persp_projection;
      break;
    case 'o':
      s->calculate_projection = ortho_projection;
      break;
    }
  } else {
    s->calculate_projection = ortho_projection;
  }

  // Set up projection and transform buffers
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    s->projection_buffer[i].x = 0;
    s->projection_buffer[i].y = 0;
  }

  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    s->transform_buffer[i] = cube_verts_template[i];
  }

  // Set up cube size
  s->orthographic_scale = 25.f;
  s->perspective_dist_z = 4.f;
  if (conf->size_flag) {
    switch (conf->size_flag_param) {
    case 's':
      s->orthographic_scale = 15.f;
      s->perspective_dist_z = 6.f;
      break;
    case 'm':
      break;
    case 'l':
      s->orthographic_scale = 35.f;
      s->perspective_dist_z = 2.5f;
      break;
    }
  }
}

void clear_buffers(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    s->transform_buffer[i] = cube_verts_template[i];
  }
}

void cleanup() {
  curs_set(1);
  endwin();
}
