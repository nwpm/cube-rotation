#include "utils.h"
#include <math.h>
#include <stdlib.h>

float get_random_float(float min, float max) {
  return min + ((float)rand() / (float)RAND_MAX) * (max - min);
}

void get_cross_prod(Vector3D a, Vector3D b, Vector3D *res) {

  float det_x = (a.y * b.z) - (a.z * b.y);
  float det_y = (a.x * b.z) - (a.z * b.x);
  float det_z = (a.x * b.y) - (a.y * b.x);

  res->x = det_x;
  res->y = -det_y;
  res->z = det_z;
}

int get_max_y_coord(int *indecies, Vector2D *vert_arr) {

  int current_index = indecies[0];
  float max_y = vert_arr[current_index].y;

  for (int i = 1; i < 4; ++i) {
    if (vert_arr[indecies[i]].y > max_y) {
      max_y = vert_arr[indecies[i]].y;
    }
  }

  return max_y;
}

int get_min_y_coord(int *indecies, Vector2D *vert_arr) {

  int current_index = indecies[0];
  float min_y = vert_arr[current_index].y;

  for (int i = 1; i < 4; ++i) {
    if (vert_arr[indecies[i]].y < min_y) {
      min_y = vert_arr[indecies[i]].y;
    }
  }

  return min_y;
}

float get_vec_norm(Vector3D vec) {
  return sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
}

void scale_vec(Vector3D vec, float scale, Vector3D *res) {
  res->x = vec.x * scale;
  res->y = vec.y * scale;
  res->z = vec.z * scale;
}

void normalize_vec(Vector3D vec, Vector3D *res) {
  float vec_norm = get_vec_norm(vec);
  scale_vec(vec, 1.f / vec_norm, res);
}

float get_dot_prod(Vector3D vec1, Vector3D vec2) {
  return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
}

void scale_rotation_speed(EulerAngle *rot_speed, float scale) {

  float rot_scaled_x = rot_speed->x * scale;
  float rot_scaled_y = rot_speed->y * scale;
  float rot_scaled_z = rot_speed->z * scale;

  if (rot_scaled_x < 0.2f || rot_scaled_x > 2.f) {
    return;
  }
  if (rot_scaled_y < 0.2f || rot_scaled_y > 2.f) {
    return;
  }
  if (rot_scaled_z < 0.2f || rot_scaled_z > 2.f) {
    return;
  }

  rot_speed->x = rot_scaled_x;
  rot_speed->y = rot_scaled_y;
  rot_speed->z = rot_scaled_z;
}

void scale_ortho_projection(Scene *s, float scale) {

  float new_scale_ortho = s->scale_ortho * scale;

  if (new_scale_ortho < 15.f || new_scale_ortho > 40.f) {
    return;
  }

  s->scale_ortho *= scale;
}

void scale_persp_projection(Scene *s, float scale) {

  float dist_z_scaled = s->distance_z * scale;

  if (dist_z_scaled < 2.f || dist_z_scaled > 7.f) {
    return;
  }

  s->distance_z = dist_z_scaled;
}
