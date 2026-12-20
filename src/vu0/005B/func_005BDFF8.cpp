#include "common.h"

typedef int Words __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };
struct Hit {
    s128 direction, zero;
    f32 value;
    s128 kind;
    s64 serial;
};

struct Self;
struct Actor {
    s32 (**vt)(Actor *, Self *, s32, Hit *);
    u8 pad4[0x30 - 4];
    Vec position;
};

struct Params {
    u8 pad0[0x20];
    f32 scale;
};

struct Item { u32 data; };

/* Layout inferred from the timer check, the actor positions and the object replacement. */
struct Self {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0x58 - 0x40];
    f32 timer;
    u8 pad5C[0x1E8 - 0x5C];
    bool active;
    u8 pad1E9[0x27C - 0x1E9];
    Item *item;
    void *context;
    u8 pad284[0x290 - 0x284];
    u8 data[1];
};

extern "C" {
s32 func_00208CE8(void *, Params *);
s32 func_002460BC(void);
void func_002464B0(void *, s32, f32, f32);
void func_00373C18(Item *, Actor *, s32, Params *, f32);
void func_00373D30(Item *);
f32 func_0037A6E4(f32 *);
void func_0037A7D0(Name *);
s32 func_0037A8AC(Actor *);
f32 func_004748AC(Vec, Vec);
extern s64 D_006A2F28;
extern s128 D_00715CF0;
extern const Name D_00715D00;
}

/* matching device: pack the low words of two lanes. */
static inline Words Pair(f32 y, f32 x)
{
    Words pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(x));
    return pair;
}

extern "C" s32 func_005BDFF8(Self *self, Actor *actor, s32 id, Params *params)
{
    if (func_0037A6E4(&self->timer) > 0.1f) {
        if (func_0037A8AC(actor)) {
            Vec d = __builtin_mips5900_vsub(15, actor->position, self->position, actor->position);
            if (__builtin_sqrtf(func_004748AC(d, d)) < 80.0f) {
                s64 serial = D_006A2F28++;
                Words xy = Pair(100.0f, 0.0f);
                Words zw = Pair(0.0f, 0.0f);
                Hit hit;
                /* matching device: keep the serial live until the final store through msg. */
                Hit *msg = &hit;
                hit.zero = 0;
                hit.direction = (s128)__builtin_mips5900_ppacw(zw, xy);
                hit.value = 10.0f;
                hit.kind = D_00715CF0;
                msg->serial = serial;
                actor->vt[6](actor, self, 0, msg);
            }
        }
        self->timer = 0.0f;
        self->active = true;
        func_002464B0(self->data, func_002460BC(), 1.0f, 1.0f);
        Name name = D_00715D00;
        func_0037A7D0(&name);
        Item *old = self->item;
        if (old) {
            func_00373D30(old);
            ::operator delete(old);
            self->item = 0;
        }
        func_00208CE8(self->context, params);
        f32 scale = params->scale;
        Item *item = (Item *)::operator new(sizeof(Item));
        func_00373C18(item, actor, id, params, scale);
        self->item = item;
        return 1;
    }
    return 0;
}
