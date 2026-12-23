#include "common.h"
#include "m2c_macros.h"

s32 func_00545614();
extern void (*D_006939D8[])(s32, void *);
extern s32 (*D_006939E8[])(s32, void *, s32, s32);

void MGSBossProcEntity_update(void *arg0) {
    if (func_00545614(arg0) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0xBC) < 0) {
            D_006939D8[M2C_FIELD(arg0, s32 *, 0xB0)](M2C_FIELD(arg0, s32 *, 0xB8), arg0 + 0x80);
            M2C_FIELD(arg0, s32 *, 0xBC) = (s32) (M2C_FIELD(arg0, s32 *, 0xBC) & 0x7FFFFFFF);
        }
        M2C_FIELD(arg0, s32 *, 0xBC) = D_006939E8[M2C_FIELD(arg0, s32 *, 0xB0)](M2C_FIELD(arg0, s32 *, 0xB8), arg0 + 0x80, M2C_FIELD(arg0, s32 *, 0xB4), M2C_FIELD(arg0, s32 *, 0xBC));
    }
}
