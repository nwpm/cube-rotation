#include "../include/transform.h"
#include <math.h>

static void normalize_angle(Cube *c, float dt) {

  c->orientation.x =
      fmodf(c->orientation.x + c->rotation_speed.x * dt, 2.0f * C_PI);
  c->orientation.y =
      fmodf(c->orientation.y + c->rotation_speed.y * dt, 2.0f * C_PI);
  c->orientation.z =
      fmodf(c->orientation.z + c->rotation_speed.z * dt, 2.0f * C_PI);
}

static void rotate(Scene *s) {

  normalize_angle(s->cube, s->dt);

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

static void normalize_verts(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    Vector2D proj_point = s->projection_buffer[i];

    s->normal_buffer[i].x = proj_point.x * 0.8 + (s->width / 2.0);
    s->normal_buffer[i].y = proj_point.y * 0.8 + (s->height / 2.0);
  }
}

void ortho_projection(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    Vector3D local_point = s->transform_buffer[i];

    s->projection_buffer[i].x = local_point.x * s->orthographic_scale;
    s->projection_buffer[i].y = local_point.y * (s->orthographic_scale / 2.f);
  }
}

void persp_projection(Scene *s) {
  for (int i = 0; i < CUBE_VERT_NUM; ++i) {
    Vector3D local_point = s->transform_buffer[i];

    float camera_dist = local_point.z - s->perspective_dist_z;
    float focus_dist = (s->height / 2.f);
    float char_aspect = 1.9;

    s->projection_buffer[i].x =
        (focus_dist * local_point.x * char_aspect) / camera_dist;
    s->projection_buffer[i].y = (focus_dist * local_point.y) / camera_dist;
  }
}

void transform(Scene *s) {

  rotate(s);
  s->calculate_projection(s);
  normalize_verts(s);
}
