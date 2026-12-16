#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 a, b; } Pair;
extern Pair D_007107F0;
s32 func_00351218(void *);
void func_00343FB8(void *);

s32 func_005A8E0C(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    if (M2C_FIELD(owner, s32 *, 0x84C) == 0) {
        Pair *p = &D_007107F0;
        s32 a = p->a;
        s32 b = p->b;
        M2C_FIELD(self, s32 *, 0x30) = b;
        M2C_FIELD(self, s32 *, 0x2C) = a;
        return func_00351218(self);
    }
    func_00343FB8(owner);
    return 0;
}
