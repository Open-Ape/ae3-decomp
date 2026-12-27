#include "common.h"
#include "m2c_macros.h"

f32 luaParam_getNumber(void *, f32);

/* Reads a whole number that the level script has set; gives the fallback if there is none. */
s32 luaParam_getInteger(void *arg0, s32 arg1) {
    return (s32) luaParam_getNumber(arg0, (f32) arg1);
}
