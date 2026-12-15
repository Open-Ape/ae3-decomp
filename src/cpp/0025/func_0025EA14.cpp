#include "common.h"

struct Sub25E {
    Sub25E();
    u8 pad[0xC0];
};

extern "C" void func_0050E270(Sub25E *s) throw();
inline Sub25E::Sub25E() { func_0050E270(this); }

struct Slot25E {
    s16 a;
    s16 b;
    s32 c;
    s32 pad8[2];
    Sub25E sub;
    Slot25E() : a(-1), b(-1), c(0) {}
};

struct Pool25E {
    Slot25E *slots;
    u32 count;
};

/* Allocates the slot array the first time. */
extern "C" void func_0025EA14(Pool25E *self, u32 n)
{
    if (self->slots == 0) {
        self->slots = new Slot25E[n];
        self->count = n;
    }
}
