// Constructor of a block of sixty float settings: points each entry of the table D_00697658 at its slot and stores
// the entry's default there, then finishes in func_0034A9CC. Retail keeps both constructor copies: the base-object
// one (C2) at 0x0034A908 and the complete-object one (C1) at 0x0034A95C.
#include "common.h"

struct Setting_0034A908 {
    u8 pad0[0x10];
    f32 def;
    f32 *value;
};

struct B_0034A908;
extern "C" {
extern Setting_0034A908 D_00697658[60];
void func_0034A9CC(void *);
}

struct B_0034A908 {
    f32 values[60];
    s32 fF0;
    B_0034A908();
};

B_0034A908::B_0034A908()
{
    f32 *p = values;
    fF0 = 0;
    for (u32 i = 0; i < 60; i++) {
        D_00697658[i].value = p;
        p++;
        *D_00697658[i].value = D_00697658[i].def;
    }
    func_0034A9CC(this);
}
