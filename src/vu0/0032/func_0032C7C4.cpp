/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four lanes in the game's order. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: the result starts unset so each operand gets its own register transfer. */
static inline u128 Add(u128 a, u128 b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, (Vec)a, (Vec)b, o);
    return (u128)o;
}

static inline u128 Sub(u128 a, u128 b)
{
    Vec o;
    o = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, o);
    return (u128)o;
}

static inline u128 Scale(u128 a, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, (Vec)a, s, o);
    return (u128)o;
}

static inline u128 SetY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}
static inline f32 GetY(u128 v)
{
    Words r = __builtin_mips5900_prot3w((Words)v);
    f32 y;
    /* matching device: read the low word of the rotated register. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}
/* Layouts inferred from the fields used here. */
struct Hit { u128 point, normal; s32 fields[3]; bool hit; };
struct Actor { u8 pad0[0x20]; u128 position; u8 pad30[0x2C]; f32 height; };
struct Owner { u8 pad0[4]; Actor *actor; };
struct State { u8 pad0[0x64]; Owner *owner; };

extern "C" {
/* matching device: returned as an integer quadword; the definition returns a float vector. */
u128 func_003544E0();
void func_002903B8(Hit *, u128, u128, s32, s32, s32, f32);
void func_0032A550(State *, u8, u128, u128, f32);
void func_0032C7C4(State *self, u8 mode)
{
    Actor *actor = self->owner->actor;
    u128 dir = func_003544E0();
    u128 pos = SetY(actor->position, actor->height);
    u128 dest = Add(pos, Scale(dir, 25.0f));
    u128 up = Pack(0.0f, 6.0f, 0.0f, 0.0f);
    u128 from = Add(Add(pos, up), Scale(dir, 2.5f));
    u128 to = Add(dest, up);
    Hit hit;
    func_002903B8(&hit, from, to, 0, 0, 0, 5.0f);
    if (hit.hit) {
        dest = Sub(hit.point, Scale(dir, 10.0f));
        dest = SetY(dest, GetY(pos));
    }
    func_0032A550(self, mode, dest, dest, 2.0f);
}
}
