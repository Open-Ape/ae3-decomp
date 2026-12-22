/* Handles an "item" or "after_generate" request: places a pickup of the requested kind. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the update and drawing functions. */
struct Pickup {
    u8 pad00[0xB0];
    s128 velocity;
    Vec up;
    f32 phase, rate;
    u8 padD8[0x129 - 0xD8];
    u8 attached, moved, timed;
    u8 pad12C[0x158 - 0x12C];
    f32 remaining;
};
struct Pool;

/* The name comes first; the other fields follow their uses here. */
struct Request {
    s128 key, keyEnd;
    s128 position;
    u8 pad30[0x54 - 0x30];
    s32 enabled;
    s32 pad58;
    s32 label;
};
struct Listener {
    void *table;
    u8 active;
};

extern "C" {
extern const s128 D_006DE970; /* item */
extern const s128 D_006DE980; /* after_generate */
extern Pool *D_006478D0;
extern u8 D_00698E48[];
s32 func_00207574(s32);
s32 func_00271764();
s32 func_003713F8(s32, Request *);
f32 func_0036F548(void *, f32, f32);
void func_004D2AEC(Pickup *, const Request *, s128, s32);
Pickup *func_004D2D98(Pool *);
void func_004D3000(Listener *self, Request *request);
}

/* matching device: compare each byte directly against the zero register. */
static inline s128 zeroBytes(s128 v)
{
    s128 r;
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* Whether the name starts with the pattern: only the pattern's nonzero bytes are compared. */
static inline s32 matches(s128 name, s128 pattern)
{
    s128 mask = zeroBytes(zeroBytes(pattern));
    s128 value = (s128)__builtin_mips5900_pand((m2c_ee_v2di)name, (m2c_ee_v2di)mask);
    /* matching device: compare the words in the pattern's register. */
    asm("pceqw %0,%1,%0" : "+r"(pattern) : "r"(value));
    s32 same;
    /* matching device: reduce the packed words with the inverted halfword mask. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(pattern));
    return same;
}

/* The unit y axis. */
static inline Vec yAxis()
{
    /* matching device: v starts unset; both VU0 instructions together write every lane. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

void func_004D3000(Listener *self, Request *request)
{
    if (self->active) {
        if (!matches(request->key, D_006DE970))
            return;
    } else {
        if (!matches(request->key, D_006DE980))
            return;
    }
    if ((u8)func_003713F8(func_00271764(), request)) {
        s32 kind = func_00207574(request->label);
        if (kind == 9 || kind == 5 || kind == 4 || kind == 3)
            return;
    }
    if (!request->enabled)
        return;
    s32 kind = func_00207574(request->label);
    s128 position = request->position;
    Pickup *pickup = func_004D2D98(D_006478D0);
    if (!pickup)
        return;
    func_004D2AEC(pickup, request, position, kind);
    pickup->up = yAxis();
    pickup->remaining = 0.0f;
    pickup->timed = 0;
    pickup->attached = 0;
    pickup->moved = 0;
    pickup->velocity = 0;
    pickup->phase = func_0036F548(D_00698E48, 0.0f, 1.0f);
    pickup->rate = func_0036F548(D_00698E48, 0.5f, 1.0f);
}
