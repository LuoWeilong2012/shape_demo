#include "circle.h"
#include "rect.h"
#include "square.h"
#include <stddef.h>
#include <stdio.h>
#include <assert.h>

int main()
{
    Shape* array[] =
    {
        (Shape*) circle_create(14),
        (Shape*) circle_create(14),
        (Shape*) circle_create(15),
        (Shape*) circle_create(16),
        (Shape*) circle_create(17),
        (Shape*) circle_create(20),
        (Shape*) circle_create(31),
        (Shape*) circle_create(15.5),
        (Shape*) circle_create(-15.5),
        (Shape*) rect_create(14,14),
        (Shape*) rect_create(15,16),
        (Shape*) rect_create(16,20),
        (Shape*) rect_create(16,31),
        (Shape*) rect_create(16,16),
        (Shape*) rect_create(-16,31),
        (Shape*)square_create(14),
        (Shape*)square_create(14),
        (Shape*)square_create(15),
        (Shape*)square_create(16),
        (Shape*)square_create(17),
        (Shape*)square_create(20),
        (Shape*)square_create(31),
        (Shape*)square_create(15.5),
        (Shape*)square_create(-15.5643),
    };
    size_t len = sizeof(array)/sizeof(array[0]);
    for (size_t i = 0;i < len;i++)
    {
        if (!array[i])
        {
            fprintf(stderr,"Failed to create shape at index %zu\n",i);
            continue;
        }
        shape_draw(array[i]);
        shape_destroy(&(array[i]));
        assert(array[i] == NULL);
    }
    return 0;
}