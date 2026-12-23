#include "common.h"
#include "m2c_macros.h"

/* The lookup reads a two-quadword key constructed in the caller's stack frame. */
typedef struct { s128 a, b; } Name;
extern Name D_00716710, D_00716730;
s32 func_00267F8C(void *, void *);
void func_00378DD4(void *);
s32 MessagePipe_take(void *, const Name *);

void BreathEntity_preDraw(void *self)
{
    Name key;
    func_00267F8C(M2C_FIELD(self, void **, 0x440), self + 0x3C0);
    M2C_FIELD(self, u8 *, 0x5C) = M2C_FIELD(self, u8 *, 0x6C);
    func_00378DD4(self + 0x384);
    if (!M2C_FIELD(self, _Bool *, 0x470)) {
        s128 hi = D_00716710.b;
        /* matching device: hold the low half in t7 during the first key copy. */
        register s128 lo asm("t7") = D_00716710.a;
        /* matching device: bind the low half before storing the key. */
        __asm__("" : "+r"(lo));
        key.b = hi;
        key.a = lo;
        if (MessagePipe_take(self + 0x468, &key))
            M2C_FIELD(self, _Bool *, 0x470) = 1;
    } else {
        key = D_00716730;
        if (MessagePipe_take(self + 0x468, &key))
            M2C_FIELD(self, _Bool *, 0x470) = 0;
    }
}
