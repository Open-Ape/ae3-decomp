// func_00189FB4: looks the handle up for key D_006D0830 and id func_001C8AE8(), stores it at manager offset 0x10,
// and if func_001C8AA4 fails for the given name calls func_001C8A80(handle, 0). Returns the entry that was found, or
// 0.
#include "common.h"

struct Pair128 {
    s128 a;
    s128 b;
};
struct Mgr {
    u8 pad[0x10];
    u8 **handle;
};

extern Mgr D_0063DD10;
extern const char D_006D0830[];
extern "C" s32 func_001C8AE8(void);
extern "C" s32 func_00246F88(void *, s32);
extern "C" s32 func_001C8AA4(u8 **, Pair128);
extern "C" s32 func_001C8A80(void **, s32);

extern "C" s32 func_00189FB4(const Pair128 *name)
{
    Mgr *m = &D_0063DD10;
    m->handle = (u8 **)func_00246F88((void *)D_006D0830, func_001C8AE8());
    s32 entry = func_001C8AA4(m->handle, *name);
    if (!entry) {
        entry = func_001C8A80((void **)m->handle, 0);
    }
    return entry;
}
