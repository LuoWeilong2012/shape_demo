#include "square.h"
#include "rect.h"
#include <stdio.h>
#include <stdlib.h>

struct Square
{
    Rect rect;
};

shape_t square_area(const Shape* self)
{
    if (!self) return 0;
    Rect rect = {.shape.vptr = NULL,.rect_pri = NULL};
    rect_init(&rect,0,0,NULL);
    shape_t area = rect.shape.vptr->area(self);
    return area;
}

shape_t square_perimeter(const Shape* self)
{
    if (!self) return 0;
    Rect rect = {.shape.vptr = NULL,.rect_pri = NULL};
    rect_init(&rect,0,0,NULL);
    shape_t perimeter = rect.shape.vptr->perimeter(self);
    return perimeter;
}

void square_draw(const Shape* self)
{
    shape_t area = shape_area(self);
    shape_t perimeter = shape_perimeter(self);
    printf("Type:Square""\tArea:"PRI_SHAPE"\tPerimeter:"PRI_SHAPE"\n",area,perimeter);
}

void square_destroy(Shape** self_ptr)
{
    if(!self_ptr || !*self_ptr) return;
    Square* self = (Square*)*self_ptr;
    free(self->rect.rect_pri);
    free(self);
    *self_ptr = NULL;
}

static const VTable vtable =
{
    .area = square_area,
    .perimeter = square_perimeter,
    .draw = square_draw,
    .destroy = square_destroy
};

Square* square_create(shape_t side)
{
    if (!(side > 0)) return NULL;          // 先校验，不合法直接返回，零分配

    Square* self = calloc(1, sizeof *self);
    if (!self) return NULL;

    self->rect.rect_pri = calloc(1, RectPrivateSize);
    if (!self->rect.rect_pri) { free(self); return NULL; }

    rect_init((Rect*)self, side, side, &vtable);
    return self;
}