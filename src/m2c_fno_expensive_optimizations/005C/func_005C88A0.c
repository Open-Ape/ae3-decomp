/* matching device: -fno-expensive-optimizations preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void func_0023C3D8();
void func_0037A450(void *, f32, f32);
void func_005C8B88(void *);
void func_005C8DA4(void *);
extern const f32 D_00635488;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
void func_005C88A0(void *arg0) {
    f32 temp_f12;
    s32 temp_s1;
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x2BC);
    temp_s1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x26C), s32 *, 0xFC);
    switch (temp_t6) {                              /* irregular */
    case 2:
        func_005C8B88(arg0);
        return;
    case 4:
        M2C_FIELD(arg0, f32 *, 0x2C0) = EE_fmaxx((f32) (M2C_FIELD(arg0, f32 *, 0x2C0) - D_00635488), 0.0f);
        M2C_FIELD(arg0, f32 *, 0x3B8) = (f32) (M2C_FIELD(arg0, f32 *, 0x3B8) + D_00635488);
        func_0037A450(arg0 + 0x340, M2C_FIELD(arg0, f32 *, 0x3B4), 0.0f);
        if (M2C_FIELD(arg0, f32 *, 0x3B8) > 1.0f) {
            M2C_FIELD(arg0, s32 *, 0x2BC) = 2;
        }
        return;
    case 3:
        if (M2C_FIELD(arg0, u8 *, 0x2B9) != 0) {
            func_005C8DA4(arg0);
            M2C_FIELD(arg0, f32 *, 0x2C0) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
            M2C_FIELD(arg0, f32 *, 0x2B4) = -0.1f;
            void *pos = arg0 + 0x270;
            if (M2C_FIELD(arg0, u8 *, 0x254)) pos = arg0 + 0x290;
            func_0023C3D8(temp_s1, pos);
            M2C_FIELD(arg0, f32 *, 0x3B8) = 0.0f;
            M2C_FIELD(arg0, f32 *, 0x3B4) = 0.0f;
            M2C_FIELD(arg0, s32 *, 0x2BC) = 4;
            temp_f12 = M2C_FIELD(arg0, f32 *, 0x3B8);
            func_0037A450(arg0 + 0x340, temp_f12, temp_f12);
            return;
        }
        break;
    }
}
