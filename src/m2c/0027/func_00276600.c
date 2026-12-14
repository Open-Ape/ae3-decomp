#include "common.h"

typedef struct {
    u128 q;
} Key;

typedef struct {
    u8 pad[0x60];
    u8 list[0x6C];
    _Bool dirty;
} Obj;

s32 func_00274988(void *, Key *);

s32 func_00276600(Obj *self, Key key) {
    self->dirty = 1;
    return func_00274988(self->list, &key);
}
