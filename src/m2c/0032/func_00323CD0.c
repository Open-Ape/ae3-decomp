#include "common.h"
#include "m2c_macros.h"
void func_003241C0(void *);
void func_0033C498(void *);
unsigned char func_00346D68(void);
void func_003499BC(void *, s32);
int func_00350988(void);
extern f32 D_00635488;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: keep the first clamp separate from both input registers. */
static inline f32 Clamp(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: keep the last clamped timer in $f1. */
static inline f32 ClampLast(f32 a, f32 b)
{
    register f32 r asm("$f1");
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

void func_00323CD0(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    s32 temp_t6;
    void *temp_s1;

    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0x10)(arg0);
    func_0033C498(*(void **)((M2C_FIELD(arg0, s32 *, 0x10) * 4) + M2C_FIELD(arg0, s32 *, 0xC)));
    temp_s1 = M2C_FIELD(arg0, void **, 4);
    if (M2C_FIELD(temp_s1, u8 *, 0x47D) == 0) {
        if (func_00350988() != 0) {
            if (M2C_FIELD(temp_s1, s32 *, 0x840) != 0x2B) {
                temp_t6 = M2C_FIELD(temp_s1, s32 *, 0x470);
                if (temp_t6 & 2) {
                    if (!(temp_t6 & 0x100)) {
                        if (func_00346D68() == 0) {
                            temp_f1 = M2C_FIELD(arg0, f32 *, 0x1C);
                            if (temp_f1 > 0.0f) {
                                M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (temp_f1 - D_00635488);
                            }
                            if (M2C_FIELD(arg0, f32 *, 0x1C) <= 0.0f) {
                                M2C_FIELD(arg0, f32 *, 0x18) = Clamp((f32) (M2C_FIELD(arg0, f32 *, 0x18) - D_00635488), 0.0f);
                            }
                        }
                    }
                }
            }
            if (M2C_FIELD(arg0, f32 *, 0x18) <= 0.0f) {
                if (M2C_FIELD(temp_s1, s32 *, 0x48C) & 0x4000) {
                    M2C_FIELD(arg0, f32 *, 0x18) = (f32) 0.00100000005f;
                }
            }
            func_003241C0(arg0);
            temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x28);
            if (temp_f1_2 > 0.0f) {
                temp_f0 = temp_f1_2 - D_00635488;
                M2C_FIELD(arg0, f32 *, 0x28) = temp_f0;
                if (temp_f0 < 0.0f) {
                    M2C_FIELD(arg0, f32 *, 0x28) = 0.0f;
                    func_003499BC(temp_s1 + 0x3D0, 0);
                }
            }
        }
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x20) - D_00635488;
        M2C_FIELD(arg0, f32 *, 0x20) = temp_f0_2;
        temp_f1_3 = ClampLast((f32) (M2C_FIELD(arg0, f32 *, 0x24) - D_00635488), 0.0f);
        M2C_FIELD(arg0, f32 *, 0x20) = EE_fmaxx(temp_f0_2, 0.0f);
        M2C_FIELD(arg0, f32 *, 0x24) = temp_f1_3;
    }
}
