#ifndef _SHAPE_H
#define _SHAPE_H

typedef double shape_t;
#define PRI_SHAPE "%.7f"

typedef struct Shape Shape;
typedef struct VTable VTable;

//typedef enum {SHAPE_READ,SHAPE_WRITE,SHAPE_SWAP} ShapeOp;

struct VTable
{
    shape_t (*area)(const Shape*);
    shape_t (*perimeter)(const Shape*);
    void (*draw)(const Shape*);
    void (*destroy)(Shape**);
};

struct Shape
{
    const VTable* vptr;
};

void shape_init(Shape* self,const VTable* vptr);
shape_t shape_area(const Shape* self);
shape_t shape_perimeter(const Shape* self);
void shape_draw(const Shape* self);
void shape_destroy(Shape** self_ptr);

#endif