/* Creates the item for a slot and starts it at a point ahead of the actor plus an offset along the vector of
   randomDirectionInSpace. Returns 1 when the slot was filled. */
#include "common.h"
#include "random_range.h"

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
s32 droppedGadget_getSlot(s32);
Item *PlayerBody_createDroppedGadget(Actor *, s32);
s128 randomDirectionInSpace();
bool LostGadget_throwTo(Item *, s128, s128, u8, u8);

s32 PlayerBody_dropGadget(Actor *self, s32 id, s128 start, u8 instant)
{
    s32 index = droppedGadget_getSlot(id);
    Item **slot = (Item **)((u32)index * sizeof(*slot) + (u32)self->items);
    if (index == -1 || *slot)
        return 0;
    Item *item = PlayerBody_createDroppedGadget(self, id);
    s128 end = add(start, scale(self->facing, 30.0f));
    s128 direction = randomDirectionInSpace();
    s128 spread = scale(direction, randomUpTo(30.0f));
    end = add(end, spread);
    end = setY(end, getY(setY(self->pos, self->height)));
    u8 failed = !LostGadget_throwTo(item, start, end, instant, 0);
    if (failed) {
        delete item;
        return 0;
    }
    *slot = item;
    return 1;
}
}
