#include "common.h"

s32 func_00252210(s32, const char *, s32, s32, s32, s32);

s32 func_00252C70(s32 *manager, const char *name, s32 id, s32 flags, s32 x, s32 y) {
    return func_00252210(*manager, name, id, flags, x, y);
}
