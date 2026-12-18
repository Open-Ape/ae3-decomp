/* matching device: -fforce-addr keeps the address calculation separate. */
#include "common.h"
#include "mmi.h"

struct Name {
    u128 lo, hi;
    Name() : lo(0), hi(0) {}
    /* matching device: reduce both packed zero comparisons with the MMI helper. */
    bool empty() const { return EQ128_ZERO(lo) && EQ128_ZERO(hi); }
};

struct Entry {
    u8 pad[0xB0];
    Name key;
};

extern "C" {
extern f32 D_0069720C;
extern Entry *D_00697210;
s32 func_003439A0(void *, s32);
void **func_004F05E8(s32);
void func_002B3DF0(void *, s32);

s32 func_00337CC4(void *self)
{
    if (func_003439A0(self, 28) && D_0069720C == 0.0f) {
        /* matching device: retain the temporary zero name on the stack. */
        Name zero;
        bool active = D_00697210->key.empty() ^ 1;
        if (active)
            return 1;
        func_002B3DF0(func_004F05E8(0), 1);
    }
    return 0;
}
}
