#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
void func_003497A8();
s32 func_00350FA8();
s32 func_00351218();
extern f32 D_00635484;
typedef struct { s32 a, b; } Pair;
extern const Pair D_007099C8;
extern M2C_UNK D_007099D0;

void func_00580574(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x3040;
    func_00345520(temp_s0, -156.0f);
    M2C_FIELD(arg0, s32 *, 0x60) = 2;
    M2C_FIELD(arg0, s32 *, 0x64) = (s32) (D_00635484 * 24.499998f * 0.016666666f);
    func_00350FA8(sp, &D_007099D0);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 3, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
#ifdef VERSION_SCPS_15096
    func_003497A8(temp_s0 + 0x3D0, 0x2C);
#else
    func_003497A8(temp_s0 + 0x3D0, 0x2D);
#endif
    M2C_FIELD(arg0, Pair *, 0x2C) = D_007099C8;
    func_00351218(arg0);
}
