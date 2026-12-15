#include "common.h"

struct Dimensions { u16 width, height; };
struct Group {
    s32 pad;
    s32 count;
    s32 *ids;
    Dimensions *sizes;
};

extern "C" s32 *func_0028A31C();
extern "C" s32 func_0028A508(s32 *, const char *);
extern "C" void func_0028A554(s32 *, s32, s32 *, s32 *);

extern "C" s32 func_00520004(Group *g, const char *key)
{
    s32 id = func_0028A508(func_0028A31C(), key);
    if (id >= 0) {
        for (s32 i = 0; i < g->count; ++i) {
            if (g->ids[i] == id)
                return i;
        }
        for (s32 i = 0; i < g->count; ++i) {
            if (g->ids[i] == -1) {
                s32 width, height;
                g->ids[i] = id;
                func_0028A554(func_0028A31C(), id, &width, &height);
                g->sizes[i].width = width;
                g->sizes[i].height = height;
                return i;
            }
        }
        id = -1;
    }
    return id;
}
