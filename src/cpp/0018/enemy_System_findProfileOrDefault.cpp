// enemy_System_findProfileOrDefault: looks the handle up for key D_006D0840 and id ExdbEnemyProfile_getTypeName(), stores it at manager offset 0x14,
// and if ExdbEnemyProfile_findRow fails for the given name calls ExdbEnemyProfile_getRow(handle, 0).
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
extern "C" s32 ExdbEnemyProfile_getTypeName(void);
extern "C" s32 configPool_findTable(void *, s32);
extern "C" s32 ExdbEnemyProfile_findRow(u8 **, Pair128);
extern "C" s32 ExdbEnemyProfile_getRow(void **, s32);

extern "C" void *enemy_System_findProfileOrDefault(const void *key)
{
    const Pair128 *name = (const Pair128 *)key;
    Mgr *m = &D_0063DD10;
    m->handle = (u8 **)configPool_findTable((void *)D_006D0840, ExdbEnemyProfile_getTypeName());
    s32 result = ExdbEnemyProfile_findRow(m->handle, *name);
    if (!result) {
        result = ExdbEnemyProfile_getRow((void **)m->handle, 0);
    }
    return (void *)result;
}
