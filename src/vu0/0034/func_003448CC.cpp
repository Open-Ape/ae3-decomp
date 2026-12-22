/* Creates the item for a slot and starts it at a point ahead of the actor plus an offset along the vector of
   func_00359D08. Returns 1 when the slot was filled. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline s128 add(s128 a, s128 b)
{
    Vec x = (Vec)a, y = (Vec)b;
    Vec r = __builtin_mips5900_vadd(15, x, y, x);
    return (s128)r;
}

static inline s128 scale(s128 a, f32 f)
{
    Vec x = (Vec)a;
    Vec r = __builtin_mips5900_vmulf(15, x, f, x);
    return (s128)r;
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: read the rotated low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline s128 setY(s128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
static inline f32 Random(f32 high)
{
    /* matching device: vf0 supplies one. */
    register Vec unit asm("vf0");
    Vec r;
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, unit, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    high *= x;
    return high;
}
#endif

/* Layouts and names inferred from the accesses below. */
struct Item {
    virtual ~Item();
};

struct Actor {
    u8 pad[0x20];
    s128 pos;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0xE0 - 0x60];
    s128 facing;
    u8 padF0[0x404 - 0xF0];
    Item *items[1];
};

extern "C" {
extern u8 D_00698E48[];
s32 func_003447B0(s32);
Item *func_003447F0(Actor *, s32);
s128 func_00359D08();
f32 func_0036F548(void *, f32, f32);
bool func_00333260(Item *, s128, s128, u8, u8);

s32 func_003448CC(Actor *self, s32 id, s128 start, u8 instant)
{
    s32 index = func_003447B0(id);
    Item **slot = (Item **)((u32)index * sizeof(*slot) + (u32)self->items);
    if (index == -1 || *slot)
        return 0;
    Item *item = func_003447F0(self, id);
    s128 end = add(start, scale(self->facing, 30.0f));
    s128 direction = func_00359D08();
#ifdef VERSION_SCPS_15096
    s128 spread = scale(direction, Random(30.0f));
#else
    s128 spread = scale(direction, func_0036F548(D_00698E48, 0.0f, 30.0f));
#endif
    end = add(end, spread);
    end = setY(end, getY(setY(self->pos, self->height)));
    u8 failed = !func_00333260(item, start, end, instant, 0);
    if (failed) {
        delete item;
        return 0;
    }
    *slot = item;
    return 1;
}
}
