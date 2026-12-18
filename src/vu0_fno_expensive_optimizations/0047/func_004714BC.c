/* matching device: -fno-expensive-optimizations for instruction scheduling and register allocation. */
#include "m2c_ee_packed.h"
#include "m2c_macros.h"
void func_001043E8();
void func_00104434();
void func_00104470();
typedef float Vec __attribute__((vector_size(16)));
typedef struct R R;
R *func_00105998(R *, const char *, u128, u128, s64);
f32 func_001062DC(Vec);
void func_0010A73C();
void func_0010A744();
void func_0010CD14();
void func_0010CD9C();
void func_0010D080();
_Bool func_0010E7F0();
void func_0010EFE0();
int func_00221644(void);
void func_00277118(void *, u32, f32);
s32 func_0047439C();
extern s64 D_006A2F28;
extern M2C_UNK D_006BE898;
extern M2C_UNK D_006BE8A0;
extern M2C_UNK D_006BF490;

void func_004714BC(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    s32 state;
    s64 serial;
    void *group;
    void *target;

    state = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (state) {
    case 0:
        func_0010CD9C(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x540);
        func_0010CD9C(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x620);
        f32 amount = -M2C_FIELD(arg0, f32 *, 0x7E4);
        f32 duration = 2.0f;

        M2C_FIELD(arg0, s32 *, 0x7EC) = 0;
        M2C_FIELD(arg0, _Bool *, 0x13A4) = 0;
        M2C_FIELD(arg0, _Bool *, 0x13A5) = 0;
        M2C_FIELD(arg0, f32 *, 0x7E8) = duration;
        M2C_FIELD(arg0, _Bool *, 0x13A6) = 0;
        M2C_FIELD(arg0, f32 *, 0x7F0) = (f32) (amount / duration);
        if (M2C_FIELD(arg0, s32 *, 0x5C) == 0xF) {
            func_0010CD14(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x14B0);
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BE898);
            func_00104470(arg0, 1);
            M2C_FIELD(arg0, f32 *, 0x6C) = 0.2f;
        } else {
            func_0010EFE0(M2C_FIELD(arg0, s32 *, 0xE0), &D_006BE8A0);
            func_00104434(arg0, 2);
        }
        group = arg0 + 0x1380;
        func_00277118(M2C_FIELD(arg0, void **, 0xE0), 0, 1.5f);
        func_0010A73C(group, 0);
        func_0010A744(group, 0);
        break;
    case 3:
        M2C_FIELD(arg0, _Bool *, 0x13A4) = 0;
        M2C_FIELD(arg0, _Bool *, 0x13A5) = 0;
        func_00277118(M2C_FIELD(arg0, void **, 0xE0), 0, 1.0f);
        func_001043E8(arg0, func_0047439C(arg0, 0), 1);
        break;
    case 2:
        if (func_0010E7F0(M2C_FIELD(arg0, s32 *, 0xE0), 0) != 0) {
            func_00104470(arg0, 1);
        }
        break;
    case 1:
        target = (void *)func_00221644();
        if (func_001062DC(M2C_FIELD(arg0, Vec *, 0xF0)) < 40.0f) {
            serial = D_006A2F28++;
            func_00105998((R *)sp, (const char *)&D_006BF490, 0, 0, serial);
            M2C_FIELD(M2C_FIELD(target, void **, 0), M2C_UNK (**)(void *, void *, M2C_UNK, void *), 0x18)(target, arg0, 0, sp);
            Vec base = M2C_FIELD(target, Vec *, 0x30);
            /* matching device: pack the vertical offset before the VU addition. */
            Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 15.0f, 0.0f, 0.0f);
            Vec point = __builtin_mips5900_vadd(15, base, offset, base);
            func_0010D080(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x8C0, (s128)point);
            func_0010CD14(M2C_FIELD(arg0, s32 *, 0x5F0) + 0x8C0);
        }
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.2f;
        break;
    }
}
