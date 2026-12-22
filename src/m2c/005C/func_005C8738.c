#include "common.h"
#include "m2c_macros.h"

void func_0037A450(void *, f32, f32);
void func_0037A6EC(void *, f32);
void func_0037A738(void *, f32);
f32 func_0037A75C(f32 *, f32, f32);
void func_005C8B88();
void func_005C8C08();
void func_005C8DA4();
extern const f32 D_00635488;

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_005C8738(void *arg0) {
    f32 temp_f12;
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x2BC);
    switch (temp_t6) {                              /* irregular */
    case 2:
        M2C_FIELD(arg0, _Bool *, 0x46C) = 1U;
        func_005C8B88(arg0);
        break;
    case 4:
        M2C_FIELD(arg0, _Bool *, 0x46C) = 1U;
        M2C_FIELD(arg0, f32 *, 0x2C0) = EE_fmaxx((f32) (M2C_FIELD(arg0, f32 *, 0x2C0) - D_00635488), 0.0f);
        M2C_FIELD(arg0, f32 *, 0x3B8) = (f32) (M2C_FIELD(arg0, f32 *, 0x3B8) + D_00635488);
        func_0037A450(arg0 + 0x340, M2C_FIELD(arg0, f32 *, 0x3B4), 0.0f);
        if (M2C_FIELD(arg0, f32 *, 0x3B8) > 1.0f) {
            M2C_FIELD(arg0, s32 *, 0x2BC) = 2;
        }
        break;
    case 3:
        M2C_FIELD(arg0, _Bool *, 0x46C) = 0U;
        if (M2C_FIELD(arg0, u8 *, 0x2B9) != 0) {
            func_005C8DA4(arg0);
            M2C_FIELD(arg0, f32 *, 0x3B8) = 0.0f;
            M2C_FIELD(arg0, _Bool *, 0x46C) = 1U;
            temp_f12 = M2C_FIELD(arg0, f32 *, 0x3B8);
            M2C_FIELD(arg0, s32 *, 0x2BC) = 4;
            M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
            M2C_FIELD(arg0, s32 *, 0x3B4) = 0;
            func_0037A450(arg0 + 0x340, temp_f12, temp_f12);
        }
        break;
    }
    if (M2C_FIELD(arg0, u8 *, 0x46C) != 0) {
        func_0037A738(arg0 + 0x468, 1.0f);
    } else {
        func_0037A6EC(arg0 + 0x468, D_00635488);
    }
    func_0037A75C(arg0 + 0x468, 0.0f, 0.5666666f);
    M2C_FIELD(arg0, u8 *, 0x254) = (u8) M2C_FIELD(arg0, u8 *, 0x264);
    func_005C8C08(arg0);
}
