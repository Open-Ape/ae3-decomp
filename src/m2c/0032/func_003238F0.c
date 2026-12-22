#include "common.h"
#include "m2c_macros.h"

s32 (***func_0020B754(s64))(M2C_UNK);               /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* static */
typedef struct { u8 pad[0x6C]; s32 v[4]; } D_00649910_t;
extern D_00649910_t D_00649910;
#define D_00649910_s D_00649910

void func_003238F0(s32 arg0, s32 arg1, s32 arg2) {
    s32 *b;
    b = (s32 *)&D_00649910;
    b += 27;
    *(b + arg1) = arg2;
}
