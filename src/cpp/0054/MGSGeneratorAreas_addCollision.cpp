#include "common.h"

/* Four quadwords are copied from the returned matrix for each entry. */
struct Mat {
    s128 rows[4];
};
struct Entry {
    u8 pad[0x20];
    s128 a, b, c;
};
struct Table {
    u8 pad[0x100];
    Entry *items[16];
    s32 count;
};

extern "C" {
void Matrix_construct(Mat *);
Mat *Matrix_fromQuaternion(Mat *, s128);
void collision_addBox(s32, s128, Mat *, s128, s32, s32);

/* Enters the boxes of the guard generator into the collision test in every frame, so that it learns which one the
 * player stands in. */
void MGSGeneratorAreas_addCollision(Table *self, s32 arg) {
    Mat copy, tmp;
    for (s32 i = 0; i < self->count; ++i) {
        Entry *entry = self->items[i];
        s128 b = entry->b;
        Matrix_construct(&tmp);
        copy = *Matrix_fromQuaternion(&tmp, b);
        s128 c = entry->c;
        collision_addBox(1, entry->a, &copy, c, arg, i);
    }
}
}
