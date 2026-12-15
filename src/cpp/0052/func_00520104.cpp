#include "common.h"

struct Obj_00520104 {
    s32 pad0;
    s32 count;
    s32 *ids;
};

extern "C" void *func_0028A31C();
extern "C" s32 func_0028A508(void *, s32);

extern "C" void func_00520104(Obj_00520104 *self, s32 key)
{
    s32 id = func_0028A508(func_0028A31C(), key);
    s32 i;
    if (id < 0) {
        return;
    }
    for (i = 0; i < self->count; i++) {
        if (self->ids[i] == id) {
            self->ids[i] = -1;
            return;
        }
    }
}
