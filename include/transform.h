#ifndef CCUBE_TRANSFORM_H
#define CCUBE_TRANSFORM_H

#include "types.h"

void transform(Scene *s);

void rotate(Scene *s);

void ortho_projection(Scene *s);
void persp_projection(Scene *s);

void normalize_verts(Scene *s);

#endif
