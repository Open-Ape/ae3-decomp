#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();              /* extern */
M2C_UNK func_00378100();                 /* extern */
M2C_UNK func_003781D0();              /* extern */
void func_0037A6DC(void *, f32);
s32 func_0037F044();                          /* extern */
void **func_0041B800(s32);
extern M2C_UNK D_006B5308;
extern s128 D_00718B28;

void func_005E2834(void *arg0) {
    s128 buf[2];
    void **obj;

    if (func_0037F044(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x170)) != 0) {
        obj = func_0041B800(0x50);
        func_0035AB88(buf, &D_00718B28);
        func_00378100(obj, buf);
        *obj = &D_006B5308;
        func_0037A6DC((u8 *)obj + 0x40, 0.0f);
        func_003781D0(arg0, obj);
    }
}
