#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
void func_00345520(void *, f32);
void func_003497A8();
s32 func_00350FA8();
s32 func_00351218();
extern void *D_00697154;
extern s64 D_006A2F28;
extern const Pair D_0070B798;
extern M2C_UNK D_0070B7A0;

void func_0058B25C(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    /* matching device: pin temp_t4 to its original register. */
    register s64 temp_t4 asm("t4");
    void *temp_s0;
    void *temp_t6;

    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    temp_t6 = M2C_FIELD(arg0, void **, 0x2C);
    M2C_FIELD(temp_s0, s32 *, 0x48C) = 0x5040;
    M2C_FIELD(temp_t6, void **, 0x44) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x840) = 0x20;
    M2C_FIELD(M2C_FIELD(temp_t6, void **, 0x40), void (**)(void *), 4)(temp_t6 + 0x40);
    func_00345520(temp_s0, -156.0f);
    temp_t4 = D_006A2F28;
    /* matching device: constrain the lifetime of temp_t4. */
    __asm__("" : "+r"(temp_t4));
    M2C_FIELD(D_00697154, _Bool *, 0x80) = 0;
    D_006A2F28 += 1;
    M2C_FIELD(arg0, s64 *, 0x50) = temp_t4;
    func_00350FA8(sp, &D_0070B7A0);
    func_0031AF8C(func_00344DA0(temp_s0), sp, 0, 1.5f);
#ifdef VERSION_SCPS_15096
    func_003497A8(temp_s0 + 0x3D0, 0x2D);
#else
    func_003497A8(temp_s0 + 0x3D0, 0x2E);
#endif
    M2C_FIELD(arg0, Pair *, 0x30) = D_0070B798;
    func_00351218(arg0);
}
