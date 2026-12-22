#include "common.h"
#include "m2c_macros.h"

void *func_0027240C();                   /* extern */
void *func_00359E74();                    /* extern */
M2C_UNK func_00441F40();                        /* extern */
extern s32 D_00649D60;

void func_00383828(void *arg0, void *arg1) {
    void *s1 = (u8 *)arg0 + 0x10;
    void *v;

    func_00441F40(s1);
    v = func_0027240C(D_00649D60, arg1);
    if (v != NULL) {
        s128 t;
        func_00359E74(s1, M2C_FIELD(v, s128 *, 0x30));
        t = M2C_FIELD(v, s128 *, 0x20);
        M2C_FIELD(arg0, s8 *, 0) = 1;
        M2C_FIELD(arg0, s128 *, 0x40) = t;
        M2C_FIELD(arg0, s128 *, 0x50) = M2C_FIELD(v, s128 *, 0x40);
    } else {
        M2C_FIELD(arg0, s8 *, 0) = 0;
    }
}
