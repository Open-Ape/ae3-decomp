/*
 * One function of object_shapes.cpp, in C.
 * matching device: only the loop with its test at the end, written with goto, comes out as in the original.
 */
#include "common.h"

typedef struct ModelShape ModelShape;
typedef void (*Method)(ModelShape *, void *model, void *object, s32 number, s32 wanted, s32 withoutBones);
struct ModelShape {
    Method *vtable;
    u8 pad04[0x54];
    s32 uses;                   /* 0x58 */
};
typedef struct { ModelShape **first, **last, **limit; void *model; } ModelShapeList;

/* Enters every shape with one of the wanted uses in theCollisionDetector for this frame: the virtual function enter of ModelShape
 * (object_shapes.h). Returns how many these were. number is that of the first shape of the set. */
s32 SensorList_submit(ModelShapeList *self, void *object, s32 wanted, s32 number, s32 withoutBones)
{
    s32 count = 0;
    s32 flag = withoutBones & 0xFF;
    ModelShape **it = self->first;
    goto test;
visit:
    {
        ModelShape *shape = *it;
        s32 uses = shape->uses;
        ++it;
        if (uses & wanted) {
            shape->vtable[3](shape, self->model, object, number, wanted, flag);
            ++count;
        }
        ++number;
    }
test:
    if (it != self->last)
        goto visit;
    return count;
}
