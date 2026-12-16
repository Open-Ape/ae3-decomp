#include "common.h"

struct Entry { u128 q[5]; };
struct Ring {
    Entry items[8];
    s32 idx;
};
struct Obj {
    u8 pad[0x290];
    Ring ring;
    bool active;
};

extern "C" {
s32 func_0044BE58(Ring *r, Entry *rec) throw();
}

extern "C" s32 func_00567ECC(Obj *self, s32 a1, s32 a2, Entry *rec)
{
    Ring *r = &self->ring;
    int accepted = func_0044BE58(r, rec);
    int result = 0;
    if (accepted) {
        s32 i = self->ring.idx;
        s32 slot = r->idx;
        self->ring.idx = (i == 7) ? 0 : i + 1;
        r->items[slot] = *rec;
        result = 2;
        if (!self->active) {
            self->active = true;
            result = 1;
        }
    }
    return result;
}
