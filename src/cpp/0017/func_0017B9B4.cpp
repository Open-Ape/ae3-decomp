// func_0017B9B4: counts updates; at the limit it restarts the count and, for the clip named by D_006CEFD0,
// steps the second state machine. Always steps the main one.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: reduce the packed comparison to a scalar. */
static inline s32 Eq128(u128 a, u128 b)
{
    s32 r;
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    struct { u128 a, b; } v;
};
struct Clip {
    u8 pad0[0x20];
    Name name;
    bool Is(const Name &n) const { return Eq128(name.v.a, n.v.a) && Eq128(name.v.b, n.v.b); }
};
struct Data {
    u8 pad0[0x10];
    Clip *clip;
    u8 pad14[0x144];
    s32 limit;
};
struct Actor {
    u8 pad0[8];
    Data *data;
    u8 padC[0x10];
    s32 mode;
    u8 pad20[0x49C];
    u8 machine[0x198];
    s32 count;
};

extern "C" const Name D_006CEFD0;
extern "C" s32 func_00183240(void *, s32);
extern "C" s32 func_0017C39C(void *, s32);

extern "C" void func_0017B9B4(void *unused, void *machine, Actor *self)
{
    if (++self->count >= self->data->limit) {
        Clip *clip = self->data->clip;
        self->count = 0;
        Name name = D_006CEFD0;
        if (clip->Is(name)) {
            if (self->mode != 1)
                self->mode = 0;
            func_00183240(self->machine, 1);
        }
    }
    func_0017C39C(machine, 0x10);
}
