#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void CollisionPart_construct(void *, s32, s32);
void vector_insert_CollisionPart(void *, void **, void **);

/* Adds a collision mesh that follows a node of the model and returns its number in the list. */
s32 ModelCollisionImpl_addPart(void *arg0, s32 arg1, s32 arg2) {
    void *copy;
    void **end;
    void *item;
    s32 first;
    s32 second;
    void *self;

    self = arg0;
    first = arg1;
    second = arg2;
    void *v = self + 4;
    item = _Znwj(0x30);
    CollisionPart_construct(item, first, second);
    copy = item;
    end = M2C_FIELD(self, void ***, 8);
    if (end != M2C_FIELD(self, void ***, 0xC)) {
        if (end != NULL) {
            *end = item;
        }
        M2C_FIELD(self, void ***, 8) = (void **) (end + 1);
    } else {
        vector_insert_CollisionPart(v, end, &copy);
    }
    return (M2C_FIELD(self, void ***, 8) - M2C_FIELD(self, void ***, 4)) - 1;
}
