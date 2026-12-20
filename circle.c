#include "circle.h"
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

struct Circle
{
    Shape shape;
    shape_t radius;
};

static shape_t circle_area(const Shape* self)
{
    if (!self) return 0;
    const Circle* circle = (const Circle*)self;
    return PI*circle->radius*circle->radius;
}

static shape_t circle_perimeter(const Shape* self)
{
    if (!self) return 0;
    const Circle* circle = (const Circle*)self;
    return 2.0*PI*circle->radius;
}

static void circle_draw(const Shape* self)
{
    if (!self) return;
    shape_t area = shape_area(self);
    shape_t perimeter = shape_perimeter(self);
    printf("Type:Circle""\tArea:"PRI_SHAPE"\tPerimeter:"PRI_SHAPE"\n",area,perimeter);
}

static void circle_destroy(Shape** self_ptr)
{
    if(!self_ptr || !*self_ptr) return;
    free(*self_ptr);
    *self_ptr = NULL;
}

static const VTable vtable =
{
    .area = circle_area,
    .perimeter = circle_perimeter,
    .destroy = circle_destroy,
    .draw = circle_draw
};

Circle* circle_create(shape_t radius)
{
    if (!(radius > 0)) return NULL;   // 注意用 !(radius > 0) 而非 radius <= 0，能拦住 NaN
    Circle* self = calloc(1, sizeof *self);
    if (!self) return NULL;
    self->radius = radius;
    shape_init((Shape*)self, &vtable);
    return self;
}

#if 0
void circle_radius(Circle* self,ShapeOp op,shape_t* basket)
{
    if (!self || !basket) return;
    shape_t temp;
    switch (op)
    {
        case SHAPE_READ:
            *basket = self->radius;
        case SHAPE_WRITE:
            self->radius = *basket;
        case SHAPE_SWAP:
            temp = self->radius;
            self->radius = *basket;
            *basket = temp;
        default:
            return;
    }
}
#endif