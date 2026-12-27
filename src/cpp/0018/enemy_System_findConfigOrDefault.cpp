// enemy_System_findConfigOrDefault: looks the handle up for key D_006D0830 and id ExdbEnemyConfig_getTypeName(), stores it at manager offset 0x10,
// and if ExdbEnemyConfig_findRow fails for the given name calls ExdbEnemyConfig_getRow(handle, 0). Returns the entry that was found, or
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
extern "C" s32 ExdbEnemyConfig_getTypeName(void);
extern "C" s32 configPool_findTable(void *, s32);
extern "C" s32 ExdbEnemyConfig_findRow(u8 **, Pair128);
extern "C" s32 ExdbEnemyConfig_getRow(void **, s32);

extern "C" s32 enemy_System_findConfigOrDefault(const Pair128 *name)
{
    Mgr *m = &D_0063DD10;
    m->handle = (u8 **)configPool_findTable((void *)D_006D0830, ExdbEnemyConfig_getTypeName());
    s32 entry = ExdbEnemyConfig_findRow(m->handle, *name);
    if (!entry) {
        entry = ExdbEnemyConfig_getRow((void **)m->handle, 0);
    }
    return entry;
}
