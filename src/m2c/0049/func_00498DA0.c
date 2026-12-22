#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288498();   /* extern */
M2C_UNK func_0038D280();                      /* extern */
void func_0038D2DC(void *, s32);                 /* extern */
M2C_UNK func_0038D610();             /* extern */
M2C_UNK func_0038DA5C();             /* extern */
s32 func_0038E4BC();               /* extern */
s32 func_0038FCC4(); /* extern */
void *func_0041B800();                       /* extern */
extern void *D_006A3320;
extern M2C_UNK D_006CA550;
extern M2C_UNK D_006CA568;
extern M2C_UNK D_006CA570;
extern M2C_UNK D_006CA580;
extern M2C_UNK D_006CA590;
extern M2C_UNK D_006CA5A0;
extern M2C_UNK D_006CA5A8;
extern M2C_UNK D_006CA5B0;
extern M2C_UNK D_006CA5B8;
extern M2C_UNK D_006CA5C0;
extern M2C_UNK D_006CA5C8;
extern M2C_UNK D_006CA5D0;

void func_00498DA0(void *arg0) {
    s32 *var_t6;
    s32 var_t5;
    s32 *temp_v0;

    var_t5 = 5;
    var_t6 = arg0 + 0x3C;
    do {
        *var_t6 = 0;
        var_t5 -= 1;
        var_t6 += 1;
    } while (var_t5 != -1);
    func_00288498(0x11, 0x10, 0);
    temp_v0 = func_0041B800(0x1C);
    temp_v0[0] = 0;
    temp_v0[2] = 0;
    temp_v0[1] = 0;
    temp_v0[3] = 0;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    *(s32 **)arg0 = temp_v0;
    if (D_006A3320 == NULL) {
        D_006A3320 = func_0041B800(1);
    }
    func_0038D2DC(temp_v0, func_0038FCC4(D_006A3320, &D_006CA570, &D_006CA550, &D_006CA568));
    func_0038D610(temp_v0, 0x11);
    func_0038DA5C(M2C_FIELD(arg0, void **, 0), 0xC);
    func_0038D280(M2C_FIELD(arg0, void **, 0));
    M2C_FIELD(arg0, s32 *, 0xC) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA5A0);
    M2C_FIELD(arg0, s32 *, 0x10) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA5A8);
    M2C_FIELD(arg0, s32 *, 0x14) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA5B0);
    M2C_FIELD(arg0, s32 *, 4) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA5B8);
    M2C_FIELD(arg0, s32 *, 8) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA5C0);
    M2C_FIELD(arg0, s32 *, 0x18) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA5C8);
    M2C_FIELD(arg0, s32 *, 0x1C) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA580);
    M2C_FIELD(arg0, s32 *, 0x20) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA590);
    M2C_FIELD(arg0, s32 *, 0x24) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA580);
    M2C_FIELD(arg0, s32 *, 0x28) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA590);
    M2C_FIELD(arg0, s32 *, 0x2C) = func_0038E4BC(M2C_FIELD(arg0, void **, 0), &D_006CA5D0);
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
}
