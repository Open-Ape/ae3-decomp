#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;

void *func_0031AF8C(void *, void *, s32, f32);
void func_0032BDB0();
void *func_00344DA0(void *);
void func_003497A8();
s32 func_00350FA8();
s32 func_00351218();
extern s32 D_00697174;
extern const Pair D_0070CAD0;
extern M2C_UNK D_0070CAD8;

void func_00592050(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    void *temp_s0;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x2C);
    temp_s0 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_t7, s32 *, 0x44) = 0;
    M2C_FIELD(M2C_FIELD(temp_t7, void **, 0x40), void (**)(void *), 4)(temp_t7 + 0x40);
    func_00350FA8(sp, &D_0070CAD8);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
#ifdef VERSION_SCPS_15096
    func_003497A8(temp_s0 + 0x3D0, 0x2D);
#else
    func_003497A8(temp_s0 + 0x3D0, 0x2E);
#endif
    if (D_00697174 != 0) {
        func_0032BDB0(D_00697174);
    }
    M2C_FIELD(arg0, Pair *, 0x30) = D_0070CAD0;
    func_00351218(arg0);
}
