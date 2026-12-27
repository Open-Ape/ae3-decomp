/*
 * The bullets and other weapons begin their effects with it. Nothing but the weapons calls it: probably it is the first
 * function of the next original file (weapons).
 */
#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));

/* Compare four packed words and reduce the mask to a single flag. */
static inline s32 Equal(u128 a, u128 b)
{
    u64 packed = equalWords(a, b);
    s64 differs;
    /* matching device: invert the packed mask with the 64-bit NOR. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(packed));
    /* matching device: read the 64-bit flag through its low word in t7, so the zero test stays a value. */
    register s64 wide asm("t7") = differs == 0;
    register s32 flag asm("t7");
    return flag;
}

struct Name {
    u128 lo, hi;
    Name() : lo(0), hi(0) {}
    bool operator==(const Name &n) const { return Equal(lo, n.lo) && Equal(hi, n.hi); }
};

struct Handle {
    s16 id, serial;
};

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

extern "C" {
/* starts an effect: name, position, size, rotation */
void effects_playAlong(Handle *, const Name *, u128, u128, u128);

/* Starts the effect with this name; scale makes it larger in all directions. rotation is a quaternion, probably. An empty name:
 * nothing, and a handle that leads nowhere. */
Handle *startScaledEffect(Handle *out, u128 position, const Name *effect, u128 rotation, f32 scale)
{
    Name name = *effect;
    /* The empty name lives only for the comparison, so the copy below reuses its stack slot. */
    if (({ Name none; name == none; })) {
        out->serial = out->id = -1;
    } else {
        Name copy = name;
        Handle handle;
        effects_playAlong(&handle, &copy, position, Pack(scale, scale, scale, 0.0f), rotation);
        *out = handle;
    }
    return out;
}
}
