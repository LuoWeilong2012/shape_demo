#include "shape.h"

void shape_init(Shape* self,const VTable* vptr)
{
    if (!self) return;
    self->vptr = vptr;
}

shape_t shape_area(const Shape* self)
{
    if (!self) return 0;
    return self->vptr->area(self);
}

shape_t shape_perimeter(const Shape* self)
{
    if (!self) return 0;
    return self->vptr->perimeter(self);
}

void shape_draw(const Shape* self)
{
    if (!self) return;
    return self->vptr->draw(self);
}

void shape_destroy(Shape** self_ptr)
{
    if(!self_ptr || !*self_ptr) return;
    (*self_ptr)->vptr->destroy(self_ptr);
}