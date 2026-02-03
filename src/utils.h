#ifndef CUBE_UTILS_H
#define CUBE_UTILS_H

#include "../include/types.h"

float get_random_float(float min, float max);
void get_cross_prod(Vector3D a, Vector3D b, Vector3D* res);

int get_max_y_coord(int *indecies, Vector2D *vert_arr);
int get_min_y_coord(int *indecies, Vector2D *vert_arr);

float get_vec_norm(Vector3D vec);
float get_dot_prod(Vector3D vec1, Vector3D vec2);

void normalize_vec(Vector3D vec, Vector3D* res);
void scale_vec(Vector3D vec, float scale, Vector3D* res);

void scale_rotation_speed(EulerAngle *rot_speed, float scale);

void scale_ortho_projection(Scene *s, float scale);
void scale_persp_projection(Scene *s, float scale);

#endif
