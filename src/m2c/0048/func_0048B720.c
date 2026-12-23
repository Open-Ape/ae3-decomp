#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_00103F8C(s32, s32);
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_00105618(void);
void func_00105634(void);
u32 func_00105FD4(s128);
_Bool func_00108AB8(void);
void func_0010BC58(void);
void func_0010BCD0(void);
void func_0010CD14(void **);
void func_0010CD9C(void *);
void func_0010EFE0(void *, const char *);
int func_0010F894(char *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void func_0026B3FC(s32, s32, s32);
void func_0026CDE0(f32);
void func_0026CE64(f32);
void func_0027651C(void *, s32);
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
void boss_White_construct(void *);
extern s8 D_00631690;
extern M2C_UNK D_006C1FF8;
extern M2C_UNK D_006C2B58;
extern f32 D_006C2B74;
extern f32 D_006C2B78;

void func_0048B720(void *arg0) {
    /* matching device: align the local buffers for quadword transfers. */
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 sp20;
    f32 *var_t7;
    s32 temp_a1;
    s32 temp_s0;
    u32 var_t6;

    var_t6 = -1U;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, u32 *, 0x60);
    }
    switch (var_t6) {
    case 0:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xE0), s8 *, 0x11D) = 1;
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
        /* fallthrough */
    case 1:
        if (func_00108AB8() == 0) {
            func_001043E8(arg0, 0, 1);
        } else {
            func_0026CDE0(0.5f);
            func_0010BCD0();
            func_00105618();
            temp_a1 = M2C_FIELD(arg0, s32 *, 0x1B0);
            if (temp_a1 != 0) {
                func_00103F8C((s32)arg0, temp_a1);
                M2C_FIELD(arg0, s32 *, 0x1B0) = 0;
            }
            func_00104470(arg0, 1);
            M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
            func_0010CD14((void **)(arg0 + 0x1740));
            func_0010CD9C(arg0 + 0x1DC0);
        }
        break;
    case 2:
        boss_White_construct(_Znwj(0x6F0));
        func_0010EFE0(M2C_FIELD(arg0, void **, 0xE0), (const char *)&D_006C1FF8);
        func_0010EFE0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), void **, 0xE0), (const char *)&D_006C1FF8);
        func_0010EFE0(M2C_FIELD(arg0, void **, 0xE0), (const char *)&D_006C1FF8);
        func_0010EFE0(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), void **, 0xE0), (const char *)&D_006C1FF8);
        {
            /* matching device: keep zero in t6. */
            register s32 zero asm("t6") = 0;
            f32 x = -20.0f;
            s128 xy;
            /* matching device: pack the first two scalar lanes. */
            __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(x));
            f32 z = 400.0f;
            /* matching device: keep zw in a0. */
            register s128 zw asm("a0");
            /* matching device: pack the upper two scalar lanes. */
            __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(z));
            /* matching device: merge both pairs into the argument. */
            __asm__("ppacw %0,%0,%1" : "+r"(zw) : "r"(xy));
            func_00105FD4(zw);
        }
        D_00631690 = 1;
        func_0027651C(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A0), void **, 0xE0), 0);
        func_0027651C(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1A4), void **, 0xE0), 0);
        func_00104470(arg0, 1);
        var_t7 = &D_006C2B74;
block_13:
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) *var_t7;
        break;
    case 3:
        temp_s0 = func_0010F894(M2C_FIELD(M2C_FIELD(arg0, void **, 0x1AC), void **, 0xE0));
        *(Name *)(sp) = Octaword_fromText((const char *)&D_006C2B58);
        func_0026B3FC(temp_s0, (s32)sp, 0);
        func_0026CE64(0.5f);
        func_0020AD90(&sp20, 4, 0, 0, 0);
        entities_killKinds(sp20);
        func_0010BC58();
        func_00104470(arg0, 1);
        var_t7 = &D_006C2B78;
        goto block_13;
    case 4:
        func_00105634();
        break;
    }
}
