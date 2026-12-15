#include "common.h"

typedef struct Inner26B {
    s32 pad0;
    void *list;
} Inner26B;

typedef struct Obj26B {
    u8 pad0[0x28];
    s32 busy;
    u8 pad2C[0x10];
    Inner26B *inner;
} Obj26B;

s32 func_003A7590(void *list);
char *func_003A75A0(void *list, s32 i);
s32 strcmp(const char *a, const char *b);

/* Whether the name is one of the entries in the object's list. */
s32 func_0026B7F0(Obj26B *self, const char *name)
{
    s32 i, n;

    if (self->busy == 0) {
        n = func_003A7590(self->inner->list);
        for (i = 0; i < n; i++) {
            if (strcmp(func_003A75A0(self->inner->list, i), name) == 0) {
                return 1;
            }
        }
    }
    return 0;
}
