#ifndef _RECT_H
#define _RECT_H

#include "shape.h"
#include <stddef.h>

typedef struct Rect Rect;
typedef struct RectPrivate RectPrivate;

extern const size_t RectPrivateSize;

struct Rect
{
    Shape shape;
    RectPrivate* rect_pri;
};

Rect* rect_create( shape_t length,shape_t width);
void rect_init(Rect* self,shape_t length,shape_t width,const VTable* vptr);

#if 0
void rect_length(Rect* self,ShapeOp op,shape_t* basket);
void rect_width(Rect* self,ShapeOp op,shape_t* basket);
#endif

#endif