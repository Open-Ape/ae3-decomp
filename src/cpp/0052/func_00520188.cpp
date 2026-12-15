#include "common.h"

struct Obj_00520188 {
    s32 pad0;
    s32 count;
    s32 *ids;
};

extern "C" s32 *func_0028A31C();
extern "C" s32 func_0028A508(s32 *, const char *);

extern "C" s32 func_00520188(Obj_00520188 *self, const char *key)
{
    s32 r = -1;
    s32 id = func_0028A508(func_0028A31C(), key);
    s32 i;
    if (id >= 0) {
        for (i = 0; i < self->count; i++) {
            if (self->ids[i] == id) {
                r = i;
                break;
            }
        }
    }
    return r;
}
