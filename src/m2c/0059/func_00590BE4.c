#include "common.h"
#include "m2c_macros.h"

s32 func_0036F508(void *, s32, s32);
s32 func_00343800(void *);
void *func_00344DA0(void *);
s32 func_00350FA8(s32, s32);
void *func_0031AF8C(void *, void *, s32, f32);
extern f32 D_00635484;
extern void *D_00697158;
extern char D_00698E48;
typedef struct { s32 values[6]; } Options;
extern const Options D_0070C508;

/* The six entries appear to form two groups of three choices. */
void func_00590BE4(void *self)
{
    Options options;
    u128 name[3];
    void *owner = M2C_FIELD(self, void **, 0x20);
    f32 scale = 1.0f;
    s32 index;

    M2C_FIELD(self, f32 *, 0xB4) = scale;
    M2C_FIELD(self, f32 *, 0xB8) = scale;
    options = D_0070C508;
    index = func_0036F508(&D_00698E48, 0, 3);
    if (func_00343800(owner))
        index += 3;
    func_00350FA8((s32)name, options.values[index]);
    func_0031AF8C(func_00344DA0(owner), name, 4, scale);
    M2C_FIELD(D_00697158, _Bool *, 0x132) = 1;
    M2C_FIELD(D_00697158, s32 *, 0x134) = (s32)((D_00635484 * 1.4999989f) * 0.016666666f);
}
