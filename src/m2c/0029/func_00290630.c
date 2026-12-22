#include "common.h"
#include "m2c_macros.h"

void func_00243FB8(void *, s32);
M2C_UNK *func_0041B800(s32);
extern M2C_UNK *D_00691FD4;

static inline M2C_UNK *mk_00290630(u8 a) {
    M2C_UNK *p = func_0041B800(4);
    func_00243FB8(p, a ? 0x100 : 0x80);
    return p;
}
void func_00290630(u8 arg0) {
    M2C_UNK *p;

    p = func_0041B800(4);
    func_00243FB8(p, arg0 ? 0x100 : 0x80);
    D_00691FD4 = p;
}
