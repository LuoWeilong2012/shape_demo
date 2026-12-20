#ifndef _CIRCLE_H
#define _CIRCLE_H

#include "shape.h"

typedef struct Circle Circle;

Circle* circle_create(shape_t radius);
//void circle_radius(Circle* self,ShapeOp op,shape_t* basket);

#endif