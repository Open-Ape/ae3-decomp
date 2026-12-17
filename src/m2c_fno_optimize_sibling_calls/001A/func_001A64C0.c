#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));

void func_002478EC(M2C_UNK *);
void func_00247D84(M2C_UNK *, v4si, v4si, f32);
void func_00248AF4(M2C_UNK *, M2C_UNK);
void func_00248B10(M2C_UNK *, M2C_UNK);
extern u8 D_006354E0;
extern u8 D_006354E9;
extern s8 D_0072C6C8;
extern M2C_UNK D_0072C6E0;

/* matching device: keep the epilogue after the last call by disabling sibling calls. */
void func_001A64C0(void *arg0) {
    void (***temp_t7)(void *, void *);
    f32 temp_f0;
    f32 temp_f2;
    s32 var_t6;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x78) + 1.0f;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x7C);
    M2C_FIELD(arg0, f32 *, 0x78) = temp_f0;
    if (temp_f2 < temp_f0) {
        M2C_FIELD(arg0, f32 *, 0x78) = temp_f2;
        temp_t7 = M2C_FIELD(arg0, void (****)(void *, void *), 0x80);
        if (temp_t7 != NULL) {
            (**temp_t7)(temp_t7, arg0);
        }
    }
    var_t6 = 0;
    if (D_006354E9 != 0) {
        var_t6 = D_006354E0 == 0;
    }
    if (var_t6 & 0xFF) {
        if (D_0072C6C8 == 0) {
            func_002478EC(&D_0072C6E0);
            D_0072C6C8 = 1;
        }
        func_00248AF4(&D_0072C6E0, 1);
        func_00248B10(&D_0072C6E0, 1);
        v4si x, y;
        /* matching device: pack the low scalar words for the first pair. */
        asm("ppacw %0,%1,%2" : "=r"(y) : "r"(0.0f), "r"(1.0f));
        /* matching device: pack the second pair separately before interleaving. */
        asm("ppacw %0,%1,%2" : "=r"(x) : "r"(1.0f), "r"(0.0f));
        func_00247D84(&D_0072C6E0, M2C_FIELD(arg0, v4si *, 0x10),
                      __builtin_mips5900_ppacw(x, y), 1.0f);
    }
}
