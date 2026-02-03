#include "../include/transform.h"
#include <math.h>
#include <ncurses.h>

#define Z_DISTANCE 4

void transform(Scene *s) {

  rotate(s);
  s->calculate_projection(s);
  normalize_verts(s);
}

void rotate(Scene *s) {

  s->cube->orientation.x = fmodf(
      s->cube->orientation.x + s->cube->rotation_speed.x * s->dt, 2.0f * C_PI);
  s->cube->orientation.y = fmodf(
      s->cube->orientation.y + s->cube->rotation_speed.y * s->dt, 2.0f * C_PI);
  s->cube->orientation.z = fmodf(
      s->cube->orientation.z + s->cube->rotation_speed.z * s->dt, 2.0f * C_PI);

  float cx = cos(s->cube->orientation.x);
  float sx = sin(s->cube->orientation.x);

  float cy = cos(s->cube->orientation.y);
  float sy = sin(s->cube->orientation.y);

  float cz = cos(s->cube->orientation.z);
  float sz = sin(s->cube->orientation.z);

  for (int i = 0; i < CUBE_VERT_NUM; ++i) {

    Vector3D p = s->cube->verts[i];

    float y1 = p.y * cx - p.z * sx;
    float z1 = p.y * sx + p.z * cx;
    float x1 = p.x;

    float x2 = x1 * cy + z1 * sy;
    float z2 = -x1 * sy + z1 * cy;
    float y2 = y1;

    float x3 = x2 * cz - y2 * sz;
    float y3 = x2 * sz + y2 * cz;
    float z3 = z2;

    s->transform_buffer[i].x = x3;
    s->transform_buffer[i].y = y3;
    s->transform_buffer[i].z = z3;
  }
}

void ortho_projection(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    Vector3D local_point = s->transform_buffer[i];
    Vector2D proj_point = s->projection_buffer[i];

    proj_point.x = local_point.x * s->scale_ortho;
    proj_point.y = local_point.y * (s->scale_ortho / 2.f);

    s->projection_buffer[i] = proj_point;
  }
}

void persp_projection(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    Vector3D local_point = s->transform_buffer[i];
    Vector2D proj_point = s->projection_buffer[i];

    float z_cam = local_point.z - s->distance_z;
    float d = (s->height / 2.f);

    float char_aspect = 1.9;

    proj_point.x = (d * local_point.x * char_aspect) / z_cam;
    proj_point.y = (d * local_point.y) / z_cam;

    s->projection_buffer[i] = proj_point;
  }
}

void normalize_verts(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    Vector2D proj_point = s->projection_buffer[i];

    s->normal_buffer[i].x = proj_point.x * 0.8 + (s->width / 2.0);
    s->normal_buffer[i].y = proj_point.y * 0.8 + (s->height / 2.0);
  }
}
