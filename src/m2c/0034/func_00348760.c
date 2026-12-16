#include "common.h"
#include "m2c_macros.h"

typedef struct S S;
f32 func_00346238(S *);
s32 func_00348C5C(void *, s32);
f32 func_0036F4D4(void *);
f32 func_0036F548(void *, f32, f32);

extern s32 D_00698E48;

void func_00348760(void *self)
{
    u8 *owner = M2C_FIELD(self, u8 **, 0);

    if (!owner[0x851] && M2C_FIELD(self, f32 *, 0x30) > 0.0f) {
        if (!(func_00346238((S *)owner) < 10.0f) && func_0036F4D4(&D_00698E48) > 0.8f) {
            s32 previous = M2C_FIELD(owner, s32 *, 0x844);
            f32 sample = func_0036F548(&D_00698E48, 0.0f, 2.0f);
            s32 flag = 1;
            if (sample != 0.0f) {
                flag = 0;
            }
            M2C_FIELD(owner, s32 *, 0x844) = flag;
            func_00348C5C(owner + 0x3D0, 0);
            M2C_FIELD(owner, s32 *, 0x844) = previous;
        }
        M2C_FIELD(self, f32 *, 0x30) -= M2C_FIELD(owner, f32 *, 0x460);
    }
}
