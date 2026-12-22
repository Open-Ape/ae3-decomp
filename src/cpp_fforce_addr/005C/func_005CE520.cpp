/* matching device: -fforce-addr keeps the address of the key in a0 before the empty test. */
#include "m2c_ee_packed.h"

/* Layouts and names are inferred from the calls and the field accesses. */
struct Name {
    s128 lo, hi;
    Name() : lo(0), hi(0) {}
};
struct Part {
    s32 unk0;
    u8 enabled;
};
struct Actor {
    virtual void slot0();
    virtual void slot1();
    virtual Part *find(s128);
};
struct Self {
    u8 pad0[0x10];
    u8 timer[0x94];
    u8 started;
    u8 padA5[0x110 - 0xA5];
    Name first;
    Name second;
    u8 pad150[0x60];
    Name key;
    u8 pad1D0[4];
    u8 opened;
    u8 active;
    u8 pad1D6[6];
    u8 silent;
};

extern "C" {
extern s128 D_00717360;
s32 func_0037A8AC(void *);
Actor *func_0020B150(Name *);
void func_00255A4C(const Name *);
void func_00385368(void *, s32);
void func_00208470(s32);
void func_002082CC(const Name *, const Name *);
}

static inline s32 equal(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce four comparison lanes to one flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

/* matching device: "same" is an extra input of the low test, so its clear stays in the delay slot. The memory
   operand keeps the test behind the first store of the empty name. */
static inline bool isNamed(Self *self, const Name &empty)
{
    s128 eq = m2c_ee_pceqw(self->key.lo, empty.lo);
    u64 packed;
    s32 same, low;
    asm("ppach %0,$0,%2" : "=r"(packed), "=r"(same) : "r"(eq));
    u64 inv = ~packed;
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(inv), "m"(empty.lo), "r"(same));
    same = 0;
    if (low)
        same = equal(self->key.hi, empty.hi) != 0;
    return same ^ 1;
}

/* Event 1 starts the timer and event 2 opens the first name, unless the named actor has its part switched off. */
extern "C" void func_005CE520(Self *self, void *actor, s32 unused, s32 event)
{
    if (func_0037A8AC(actor)) {
        self->active = 1;
        if (isNamed(self, Name())) {
            if (!func_0020B150(&self->key)->find(D_00717360)->enabled)
                return;
        }
        switch (event) {
        case 1:
            self->started = 1;
            func_00385368(self->timer, 1);
            if (self->silent)
                func_00208470(0);
            else
                func_002082CC(&self->first, &self->second);
            break;
        case 2:
            if (!self->opened) {
                self->opened = 1;
                func_00255A4C(&self->first);
            }
            break;
        }
    }
}
