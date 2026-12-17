#include "common.h"
#include "m2c_macros.h"
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a); }

s128 func_00174998(void *, s128 *, f32);
s128 func_00186868(void *, s128 *);
void func_00276234(void *arg0, s128 *arg1);
void func_002782E0(void *);
s128 func_0044BD3C(f32, f32, f32, f32);

/* matching device: -fforce-addr keeps both vector arguments addressable. */
s32 func_00174D60(void *arg0) {
    s128 pos;
    s128 sp10;
    s128 sp20;
    s128 sp30;
    s128 temp_s0_2;
    s128 temp_v0;
    void **temp_a0;
    void **temp_a0_2;
    void **temp_t7;
    void *temp_a0_3;
    void *temp_s0;
    void *temp_t6;
    void *temp_t7_2;
    void *temp_t7_3;

    temp_s0 = arg0 + 0x4E0;
    temp_t6 = M2C_FIELD(arg0, void **, 8);
    if (M2C_FIELD(temp_t6, s32 *, 0xB0) != 0) {
        M2C_FIELD(temp_t6, s32 *, 0xB0) = 0;
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x4B0);
    M2C_FIELD(*temp_t7, M2C_UNK (**)(void *, void *), 0x28)(temp_t7, arg0 + 0x4B0);
    temp_a0 = M2C_FIELD(arg0, void ***, 0x4D4);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void *, void *), 0x40)(temp_a0, arg0 + 0x4D4);
    /* matching device: separate the virtual calls for scheduling. */
    while (0) {}
    temp_a0_2 = M2C_FIELD(arg0, void ***, 0x4E0);
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void *, void *), 0x40)(temp_a0_2, temp_s0);
    func_002782E0(M2C_FIELD(M2C_FIELD(arg0, void **, 8), void **, 0x14));
    temp_t7_2 = M2C_FIELD(arg0, void **, 8);
    pos = M2C_FIELD(M2C_FIELD(temp_t7_2, void **, 0x14), s128 *, 0x40);
    sp10 = func_00186868(M2C_FIELD(temp_t7_2, void **, 0x4C), &pos);
    func_00276234(M2C_FIELD(M2C_FIELD(arg0, void **, 8), void **, 0x14), &sp10);
    if (M2C_FIELD(*M2C_FIELD(temp_s0, void ***, 4), s32 (**)(s32), 8)(M2C_FIELD(arg0, s32 *, 0x4E4)) != 1) {
        temp_t7_3 = M2C_FIELD(arg0, void **, 8);

        f32 y = M2C_FIELD(temp_t7_3, f32 *, 0x88);

        temp_s0_2 = M2C_FIELD(M2C_FIELD(temp_t7_3, void **, 0x14), s128 *, 0x40);
        temp_v0 = func_0044BD3C(0, y, 0, 0);
        sp20 = EE_vsub_xyzw(EE_qmtc2_ni(temp_s0_2), EE_qmtc2_ni(temp_v0));
        sp30 = EE_vadd_xyzw(EE_qmtc2_ni(func_00174998(arg0, &sp20, 100.0f)), EE_qmtc2_ni(temp_v0));
        temp_a0_3 = M2C_FIELD(arg0, void **, 8);
        if (M2C_FIELD(temp_a0_3, _Bool *, 0x90) != 0) {
            func_00276234(M2C_FIELD(temp_a0_3, void **, 0x14), &sp30);
        }
    }
    return 0;
}
