#include "common.h"
#include "m2c_macros.h"

s32 func_00327B9C();                          /* extern */
s32 func_0033CD88();              /* extern */
s8 func_00343800();                        /* extern */
s64 func_003439A0();              /* extern */
s32 func_00351218();                 /* extern */
M2C_UNK func_005877B4();                      /* extern */
typedef struct { s32 a, b; } Pair8;
extern Pair8 D_0070ABE0;

void func_005872A4(void *arg0) {
    void *t6 = M2C_FIELD(arg0, void **, 0x2C);
    void *s1 = M2C_FIELD(arg0, void **, 0x20);
    s32 c = 0;

    if (M2C_FIELD(t6, s32 *, 0x64) >= 4) {
        c = func_00343800(M2C_FIELD(t6, void **, 4)) == 0;
    }
    if ((u8)c) {
        func_00327B9C(M2C_FIELD(arg0, void **, 0x2C));
        return;
    }
    if (func_00343800(s1) == 0 && M2C_FIELD(arg0, u8 *, 0x3D) != 0 && func_003439A0(s1, 4) == 0) {
        func_0033CD88(s1, 8);
        return;
    }
    if (--M2C_FIELD(arg0, s32 *, 0x38) <= 0) {
        s32 a = D_0070ABE0.a;
        s32 b = D_0070ABE0.b;
        M2C_FIELD(arg0, s32 *, 0x30) = a;
        M2C_FIELD(arg0, s32 *, 0x34) = b;
        func_00351218(arg0);
        return;
    }
    func_005877B4(arg0);
}
