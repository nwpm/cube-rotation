#ifndef CCUBE_TYPES_H
#define CCUBE_TYPES_H

#include <ncurses.h>
#include <stdbool.h>

#define CUBE_VERT_NUM 8
#define CUBE_EDGE_NUM 12
#define CUBE_FACES_NUM 6

#define C_PI 3.14159265358979323846264338327950288

typedef struct {
  float x;
  float y;
  float z;
} Vector3D;

typedef struct {
  float x;
  float y;
} Vector2D;

typedef struct {
  int v_begin;
  int v_end;
} Edge;

typedef struct {
  int indices[4];
  float avg_z;
  float illum_intensity;
  bool is_visible;
} Face;

typedef Vector3D EulerAngle;

typedef struct {

  Vector3D verts[CUBE_VERT_NUM];
  EulerAngle orientation;
  EulerAngle rotation_speed;

  Face faces[CUBE_FACES_NUM];
  Edge edges[CUBE_EDGE_NUM];

} Cube;

typedef struct Scene {

  Cube *cube;
  WINDOW *log_win;
  void (*calculate_projection)(struct Scene *s);

  Vector3D transform_buffer[CUBE_VERT_NUM];
  Vector2D projection_buffer[CUBE_VERT_NUM];
  Vector2D normal_buffer[CUBE_VERT_NUM];

  Vector3D light;

  float dt;

  float orthographic_scale;
  float perspective_dist_z;

  int width;
  int height;

  bool edge_mod;
  bool face_mod;
  bool log_menu;

} Scene;

typedef struct {
  bool cflag;
  char cflag_param;

  bool anim_flag;
  char anim_flag_param;

  bool size_flag;
  char size_flag_param;

  bool edgemod_flag;
  bool facemod_flag;

  bool proj_flag;
  char proj_flag_param;

  bool speed_flag;
  char speed_flag_param;

  bool info_flag;
} CubeConfig;

#endif
