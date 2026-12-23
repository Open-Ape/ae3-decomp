#include "common.h"
#include "m2c_macros.h"

s32 func_00170030(s32, s128);

s32 EnemyEntity_base_doQuery(s32 arg0, s128 arg1) {
    return func_00170030(arg0 + 0x80, arg1);
}
