/* Looks for an entry of kind 5 within 20 degrees of the direction the actor faces and passes the result to the alert
   object. In the stage "tb_saru" the last such entry only counts when it is closer than 300 units. Field names are
   inferred.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0.w supplies the numerator of the reciprocal square root. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Actor {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x5C - 0x30];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    u128 facing;
};
struct Entry { u8 pad0[0x50]; u128 position; s32 kind; };
struct Alert;
struct State { u8 pad0[0x20]; Actor *actor; u8 pad24[0x14]; Alert *alert; };

extern "C" {
extern s32 D_00649098;
Entry *func_00235278(s32);
f32 func_0036DBF4(f32);
const Name *func_00207F78();
Name func_0035AB88(const char *);
void func_00322F6C(Alert *, bool);
}

static inline f32 GetX(u128 v)
{
    f32 x;
    /* matching device: read the low word of the 128-bit register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline s32 Equal(u128 a, u128 b)
{
    Words bits = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(__int128_t)0, (Halves)bits);
    __int128_t wide = (__int128_t)packed;
    u64 low = wide;
    s32 result;
    /* matching device: reduce the packed lane masks to a 32-bit flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(low));
    return result;
}

static inline bool operator==(const Name &a, const Name &b)
{
    return Equal(a.lo, b.lo) && Equal(a.hi, b.hi);
}

static inline u128 Sub(u128 a, u128 b)
{
    Vec o;
    o = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, o);
    return (u128)o;
}

static inline f32 Dot(u128 a, u128 b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX((u128)d);
}

static inline f32 Length(u128 v)
{
    return __builtin_sqrtf(Dot(v, v));
}

static inline u128 Normalize(u128 v)
{
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return (u128)r;
}

static inline u128 Position(const Actor *actor) { return WithY(actor->position, actor->height); }

static inline bool Within(u128 a, u128 b, f32 limit)
{
    return Dot(a, b) > limit;
}

extern "C" void func_00323114(State *self)
{
    Actor *actor = self->actor;
    bool found = false;
    for (s32 i = 0; i < D_00649098;) {
        Entry *entry = func_00235278(i);
        f32 limit = func_0036DBF4(0.3490658f);
        u128 point = entry->position;
        u128 offset = WithY(Sub(point, Position(actor)), 0.0f);
        u128 toward = Normalize(offset);
        /* matching device: count here, so the step is scheduled into the vector code. */
        i++;
        if (Within(toward, actor->facing, limit) && entry->kind == 5) {
            if (*func_00207F78() == func_0035AB88("tb_saru"))
                found = Length(Sub(point, Position(actor))) < 300.0f;
            else
                found = true;
        }
    }
    func_00322F6C(self->alert, found);
}
