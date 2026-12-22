// Appends a point shape to a shape list and returns its index. The matrix form is func_00285B68.
#include "common.h"

// Two 32-byte names, copied as quadwords. The element type is not known: it only has to differ from the point type
// and from s32, or the compiler keeps the copies in order with the other stores.
struct Name {
    f32 v[8];
} __attribute__((aligned(16)));

struct Shape;

struct ShapeList {
    Shape **begin, **end, **capacity;
};

extern "C" {
extern u8 D_006AF880[];
/* matching device: typed view of the generic pointer-vector append. */
void func_0051FCC0(ShapeList *, Shape *const *);
}

struct Shape {
    const void *vtable;
    u8 pad4[12];
    Name first, second;
    s32 type, index, id;
    u8 pad5C[4];
    s128 point;

    Shape(s32 shapeId, const Name &a, const Name &b, s128 p)
    {
        first = a;
        second = b;
        type = 1;
        index = -1;
        id = shapeId;
        vtable = D_006AF880;
        point = p;
    }
};

extern "C" s32 func_00285AA8(ShapeList **owner, s32 id, const Name &first, const Name &second, s128 point)
{
    ShapeList *list = *owner;
    Shape *shape = new Shape(id, first, second, point);
    func_0051FCC0(list, &shape);
    return (list->end - list->begin) - 1;
}
