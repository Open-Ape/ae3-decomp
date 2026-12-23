/* matching device: -fno-expensive-optimizations for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void func_00165220();
void func_00168AD8(f32, f32);
void func_00332428();
void func_0034683C();
s32 func_00351218();
void func_00356708(void *, f32, f32);
extern const Pair D_00709F38;

s32 func_00581E40(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
#ifdef VERSION_SCPS_15096
    func_00165220(arg0 + 0x74);
#else
    func_00165220(arg0 + 0x76);
#endif
    M2C_FIELD(temp_s0, s32 *, 0x48C) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x48C) & ~0x100);
    M2C_FIELD(temp_s0, s32 *, 0x414) = 1;
    func_0034683C(temp_s0);
    {
        f32 angle = 20.943947f;
        func_00356708(temp_s0 + 0x10, angle, 3.1415923f);
    }
    func_00168AD8(0.1f, 0.0f);
    func_00332428(temp_s0 + 0x2E8, 0xB);
    M2C_FIELD(arg0, Pair *, 0x2C) = D_00709F38;
    return func_00351218(arg0);
}
