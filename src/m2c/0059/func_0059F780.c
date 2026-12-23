#include "common.h"
#include "m2c_macros.h"

void func_00207FFC();
void *func_0020BA94();
void func_0020BC3C(void *, s32, f32);
void func_003215B4();
void **func_0032161C();
void func_00349D04(void *, M2C_UNK, f32);
s32 func_00351218();
extern f32 D_00635488;
extern f32 D_0069720C;
extern void *D_00697210;
typedef struct { s32 a, b; } Pair;
extern const Pair D_0070F218;

s32 func_0059F780(void *arg0) {
    void *temp_t7;
    void *temp_t6;
    void *temp_v0;

    temp_t6 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_t6, s32 *, 0x48C) = 0x240;
    M2C_FIELD(temp_t6, s32 *, 0x840) = 0x13;
    temp_v0 = func_0020BA94();
    M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(temp_v0, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x50) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    func_00207FFC(D_00697210 + 0xB0);
    M2C_FIELD(func_0032161C(), s32 *, 4) = 2;
    temp_t7 = M2C_FIELD(D_00697210, void **, 0x1D0);
    if (temp_t7 != 0) {
        func_0020BC3C(temp_t7, 0, 0);
        func_003215B4();
    }
    func_00349D04(M2C_FIELD(arg0, void **, 0x20) + 0x3D0, 0, 0.35f);
    M2C_FIELD(arg0, s32 *, 0x2C) = D_0070F218.a;
    M2C_FIELD(arg0, s32 *, 0x30) = D_0070F218.b;
    D_0069720C = D_00635488 * 30.0f;
    return func_00351218(arg0);
}
