#include "rect.h"
#include <stdlib.h>
#include <stdio.h>

struct RectPrivate
{
    shape_t length;
    shape_t width;
};

const size_t RectPrivateSize = sizeof(RectPrivate);

static shape_t rect_area(const Shape* self)
{
    if (!self) return 0;
    const Rect* rect = (const Rect* ) self;
    return rect->rect_pri->length * rect->rect_pri->width;
}

static shape_t rect_perimeter(const Shape* self)
{
    if (!self) return 0;
    const Rect* rect = (const Rect*) self;
    return (rect->rect_pri->length+rect->rect_pri->width)*2;
}

static void rect_draw(const Shape* self)
{
    if (!self) return;
    shape_t area = shape_area(self);
    shape_t perimeter = shape_perimeter(self);
    printf("Type:Rect""\tArea:"PRI_SHAPE"\tPerimeter:"PRI_SHAPE"\n",area,perimeter);
}

static void rect_destroy(Shape** self_ptr)
{
    if(!self_ptr || !*self_ptr) return;
    Rect* rect = (Rect*) *self_ptr;
    free(rect->rect_pri);
    free(rect);
    *self_ptr = NULL;
}

static const VTable vtable = 
{
    .area = rect_area,
    .perimeter = rect_perimeter,
    .draw = rect_draw,
    .destroy = rect_destroy
};

Rect* rect_create(shape_t length, shape_t width)
{
    if (!(length > 0 && width > 0)) return NULL;

    Rect* self = calloc(1, sizeof *self);
    if (!self) return NULL;

    self->rect_pri = calloc(1, sizeof(RectPrivate));
    if (!self->rect_pri)
    {
        free(self);
        return NULL;
    }

    self->rect_pri->length = length;
    self->rect_pri->width  = width;
    shape_init((Shape*)self, &vtable);
    return self;
}

void rect_init(Rect* self, shape_t length, shape_t width, const VTable* vptr)
{
    if (!self) return;

    if (self->rect_pri)
    {
        self->rect_pri->length = length;
        self->rect_pri->width  = width;
    }

    shape_init((Shape*)self, vptr ? vptr : &vtable);
}


// Old
#if 0
void rect_length(Rect* self,ShapeOp op,shape_t* basket)
{
    if (!self || !basket) return;
    shape_t temp;
    switch (op) {
        case SHAPE_READ:
            *basket = self->rect_pri->length;
        case SHAPE_WRITE:
            self->rect_pri->length = *basket;
        case SHAPE_SWAP:
            temp = self->rect_pri->length;
            self->rect_pri->length = *basket;
            *basket = temp;
    }
}

void rect_width(Rect* self,ShapeOp op,shape_t* basket)
{
    if (!self || !basket) return;
    shape_t temp;
    switch (op) {
        case SHAPE_READ:
            *basket = self->rect_pri->width;
        case SHAPE_WRITE:
            self->rect_pri->width = *basket;
        case SHAPE_SWAP:
            temp = self->rect_pri->width;
            self->rect_pri->width = *basket;
            *basket = temp;
    }
}
#endif