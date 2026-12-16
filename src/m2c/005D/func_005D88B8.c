#include "common.h"
#include "m2c_macros.h"

void func_0020AE70();
void func_003759DC();
void func_0037D5C0();
extern M2C_UNK D_006B4EE8;
extern M2C_UNK D_00718208;

void func_005D88B8(void *arg0, void *arg1) {
    func_0020AE70(arg0, &D_00718208, 0x90, arg1, 5);
    M2C_FIELD(arg0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4EE8;
    M2C_FIELD(arg0, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    func_003759DC(arg0 + 0x80);
    M2C_FIELD(arg0, _Bool *, 0x84) = 0;
    func_0037D5C0(arg0 + 0x88);
}
