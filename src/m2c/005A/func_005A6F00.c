#include "common.h"
#include "m2c_macros.h"

typedef struct Owner Owner;
typedef struct State State;
typedef struct { s32 a, b; } Pair;
extern const Pair D_00710188;
s32 func_00325E2C(Owner *);
void *func_00326030(s32);
State *func_0033EA10(Owner *);
s32 func_003439A0(Owner *, s32);
s32 func_00350988(void);
s32 func_00351218(void *);

s32 func_005A6F00(void *self)
{
    Owner *actor = M2C_FIELD(self, Owner **, 0x20);
    if (func_003439A0(actor, 12) && func_00350988() != 7) {
        Pair *out = (Pair *)((u8 *)self + 0x2C);
        /* matching device: set up the receiver between the two word loads. */
        s32 first = D_00710188.a;
        register void *receiver asm("a0") = self;
        s32 second = D_00710188.b;
        out->a = first;
        out->b = second;
        return func_00351218(receiver);
    }
    if (func_003439A0(actor, 8))
        return (s32)func_0033EA10(actor);
    Owner *current = M2C_FIELD(self, Owner **, 0x20);
    s32 result;
    if (func_00325E2C(current))
        result = (s32)func_00326030((s32)current);
    else
        result = 0;
    return result;
}
