// func_0018A028: looks the handle up for key D_006D0840 and id func_001C9944(), stores it at manager offset 0x14, and if
// func_001C9900 fails for the given name calls func_001C98DC(handle, 0).
#include "common.h"

struct Pair128 {
    s128 a;
    s128 b;
};
struct Mgr {
    u8 pad[0x14];
    u8 **handle;
};

extern Mgr D_0063DD10;
extern const char D_006D0840[];
extern "C" s32 func_001C9944(void);
extern "C" s32 func_00246F88(void *, s32);
extern "C" s32 func_001C9900(u8 **, Pair128);
extern "C" s32 func_001C98DC(void **, s32);

extern "C" void *func_0018A028(const void *key)
{
    const Pair128 *name = (const Pair128 *)key;
    Mgr *m = &D_0063DD10;
    m->handle = (u8 **)func_00246F88((void *)D_006D0840, func_001C9944());
    s32 result = func_001C9900(m->handle, *name);
    if (!result) {
        result = func_001C98DC((void **)m->handle, 0);
    }
    return (void *)result;
}
