#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
void **func_0032161C();
void *func_00344DA0(void *);
s32 func_00350FA8(void *, const void *);
s32 func_00351218(void *);
typedef struct { s32 a, b; } Pair;
extern const Pair D_00711008;
extern M2C_UNK D_00711010;

s32 func_005AE2FC(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void **temp_v0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s32 *, 0x840) = 0x18;
    temp_v0 = func_0032161C();
    M2C_FIELD(*temp_v0, void (**)(void **, M2C_UNK), 0x1C)(temp_v0, 0);
    func_00350FA8(sp, &D_00711010);
    func_0031AF8C(func_00344DA0(temp_s1), sp, 4, 1.0f);
    M2C_FIELD(arg0, s32 *, 0x30) = D_00711008.b;
    M2C_FIELD(arg0, s32 *, 0x40) = 2;
    M2C_FIELD(arg0, s32 *, 0x2C) = D_00711008.a;
    return func_00351218(arg0);
}
