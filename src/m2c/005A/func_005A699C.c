#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
void **func_0032161C();
M2C_UNK *func_0034367C();
void *func_00344DA0(void *);
int func_00350988();
s32 func_00350FA8();
s32 func_00351218();
typedef struct { s32 a, b; } Pair;
extern const Pair D_00710110;
extern M2C_UNK D_00710118;

s32 func_005A699C(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    f32 var_f20;
    void **temp_v0;
    void *temp_s0;

    var_f20 = 1.0f;
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x840) = 7;
    M2C_FIELD(temp_s0, s32 *, 0x8B8) = 1;
    if (func_00350988() != 5) {
        var_f20 = 0.5f;
    }
    func_00350FA8(sp, func_0034367C(temp_s0, &D_00710118, -1));
    func_0031AF8C(func_00344DA0(temp_s0), sp, M2C_FIELD(arg0, s32 *, 0x38), var_f20);
    temp_v0 = func_0032161C();
    M2C_FIELD(*temp_v0, void (**)(void **, M2C_UNK), 0x1C)(temp_v0, 1);
    M2C_FIELD(arg0, Pair *, 0x2C) = D_00710110;
    return func_00351218(arg0);
}
