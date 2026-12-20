#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

extern s128 D_00709C10;
void *func_0033DEF0(s32, u8);
void func_00344798(void *);
s32 func_00350988(void);
s32 func_00339BF0(u8 *, f32);
void *func_00339D88(void *, s32, f32);
void *func_00326128(void *);
void *func_0033E1F8(s32);
void *func_00325000(void *);

/* matching device: compare all four words of the state key. */
static inline s32 IsCurrent(void *self)
{
    void *state = M2C_FIELD(self, void **, 0x24);
    return EQ128(M2C_FIELD(state, s128 *, 0x10), D_00709C10);
}

void *func_00324E5C(void *self)
{
    u8 *owner = M2C_FIELD(self, u8 **, 0x20);
    if ((M2C_FIELD(owner, s32 *, 0x334) & 2) && M2C_FIELD(owner, s32 *, 0x840) != 0x26)
        return func_0033DEF0((s32)owner, 0);

    s32 *entry = M2C_FIELD(owner, s32 **, 0x340);
    s32 missing = 0;
    if (entry) {
        if (*entry)
            goto extra;
        missing = 1;
    }
join:
    if ((missing || M2C_FIELD(owner, f32 *, 0x5C) < -1000.0f) && !IsCurrent(self)) {
        func_00344798(owner);
        if (func_00350988()) {
reset:
            return func_00326128(owner);
        }
        return func_0033E1F8((s32)owner);
    }
    void *result = func_00325000(self);
    /* matching device: use the common epilogue for the fallback call. */
    asm("" : "+r"(result));
    return result;

extra:
    if (!owner[0x851] && func_00339BF0(owner, 0.0f) && !IsCurrent(self)) {
        func_00344798(owner);
        if (func_00350988())
            goto reset;
        return func_00339D88(M2C_FIELD(owner, void **, 4), 0, 1.0f);
    }
    goto join;
}
