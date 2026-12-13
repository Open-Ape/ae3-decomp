#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254E68(void *, void *);
void func_00255B34(void);
void func_002565D8(void *);
M2C_UNK func_0026CD6C(f32);
void func_002D0EDC(s32, s32);
void *_Znwj(M2C_UNK);                               /* extern */
M2C_UNK func_00256620(M2C_UNK *);                   /* extern */
M2C_UNK func_002D28E8(void *);                      /* extern */
extern void *D_00693CCC;
extern M2C_UNK D_006FCD28;
extern s8 D_0072C798;
extern M2C_UNK D_00771530;

void func_002D2C3C(void) {
    s32 *var_a0;
    s32 var_t7;
    void *temp_s1;
    void *temp_v0;

    temp_s1 = D_00693CCC;
    M2C_FIELD(temp_s1, s32 *, 0x55C) = 0;
    M2C_FIELD(temp_s1, s16 *, 0x564) = 0;
    M2C_FIELD(temp_s1, s32 *, 0x56C) = 0;
    func_002D0EDC(M2C_FIELD(temp_s1, s32 *, 0x548), (s32) (temp_s1 + 0x20));
    func_0026CD6C(0.3f);
    func_00255B34();
    if (M2C_FIELD(temp_s1, void **, 0x540) == NULL) {
        temp_v0 = _Znwj(0x40);
        func_00254E68(temp_v0, &D_006FCD28);
        M2C_FIELD(temp_s1, void **, 0x540) = temp_v0;
    }
    func_002D28E8(temp_s1);
    var_a0 = temp_s1 + 0x580;
    var_t7 = 4;
    do {
        *var_a0 = 0;
        var_t7 -= 1;
        var_a0 += 4;
    } while (var_t7 >= 0);
    if (D_0072C798 == 0) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    func_00256620(&D_00771530);
}
