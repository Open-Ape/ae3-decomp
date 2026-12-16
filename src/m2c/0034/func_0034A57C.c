#include "common.h"
#include "m2c_macros.h"

void func_0033FCE4(void *, s32);
void func_0034675C(void *, f32);
void func_003509AC(s32, s32);
void func_0033FD90(void *);
void func_00324260(void *, s32);

void func_0034A57C(void *self, s32 key)
{
    void *owner = M2C_FIELD(self, void **, 4);
    void *object = M2C_FIELD(owner, void **, 0x58);
    void *p = M2C_FIELD(object, void **, 0x40);

    switch (key) {
    case 0:
    case 1:
    case 2:
        func_0033FCE4(M2C_FIELD(owner, void **, 0x58), key == 2 ? 10 : key == 1 ? 5 : 1);
        break;
    case 4:
        func_0034675C(p, 20.0f);
        break;
    case 5:
        func_0034675C(p, 100.0f);
        break;
    case 7:
        func_003509AC(1, 1);
        break;
    case 8:
        func_003509AC(2, 1);
        break;
    case 9:
        func_0033FD90(M2C_FIELD(owner, void **, 0x58));
        break;
    case 10:
    case 11:
        func_00324260(M2C_FIELD(p, void **, 4), key == 11);
        break;
    }
}
