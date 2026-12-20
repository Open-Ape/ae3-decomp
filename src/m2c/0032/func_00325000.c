#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

extern void **D_00697CF0;
extern s128 D_00709AD0;
s128 func_003235C8(void);
s32 func_003815DC(void *);
s32 func_00350988(void);
void func_003817D0(void *);
void *func_0033E5D8(s32);
void *func_0033DEF0(s32, u8);

void *func_00325000(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    s32 up = M2C_FIELD(owner, f32 *, 0x24C) >= 0.0f;
    if ((u8)up)
        return NULL;

    void *state = M2C_FIELD(self, void **, 0x24);
    s128 key = func_003235C8();
    /* matching device: use the packed comparison for the state key. */
    if (EQ128(M2C_FIELD(state, s128 *, 0x10), key))
        return NULL;
    s32 idle = M2C_FIELD(owner, f32 *, 0x834) == 0.0f;
    if (!(u8)idle)
        return NULL;

    void **manager = D_00697CF0;
    void *p = M2C_FIELD(*manager, void *(**)(void **, s128), 8)(manager, D_00709AD0);
    if (!p || !func_003815DC(p))
        return NULL;
    if (func_00350988() == 3) {
        func_003817D0(p);
        M2C_FIELD(owner, u8 *, 0x47E) = 1;
        return func_0033E5D8((s32)owner);
    }
    if (M2C_FIELD(owner, s32 *, 0x840) != 0x26)
        return func_0033DEF0((s32)owner, 0);
    return NULL;
}
