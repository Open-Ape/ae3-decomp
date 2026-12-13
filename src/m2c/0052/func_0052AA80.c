#include "common.h"
#include "m2c_macros.h"

void func_0026CAE0(void);
void func_0026CB18(void);
M2C_UNK func_0026CD6C(f32);
M2C_UNK func_00288498(M2C_UNK, M2C_UNK, M2C_UNK);
void func_0035AB88(void *, void *);
M2C_UNK func_0036EDFC(void *);
void func_0052C494(void *);
M2C_UNK func_00203460(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_006F1320;
extern M2C_UNK D_006F1330;

void func_0052AA80(void *arg0) {
    u8 sp[32];
    if (M2C_FIELD(arg0, u8 *, 0x230) != 0) {
        func_0035AB88(sp, &D_006F1320);
        func_00203460(sp, 1);
    }
    func_0036EDFC(&D_006F1330);
    func_00288498(1, 8, 8);
    func_00288498(3, 8, 8);
    func_00288498(6, 8, 8);
    func_0052C494(arg0 + 0x10);
    func_0026CB18();
    func_0026CAE0();
    func_0026CD6C(1.0f);
}
