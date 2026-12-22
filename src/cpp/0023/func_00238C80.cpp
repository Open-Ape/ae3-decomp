/* Starts an effect by name at a position with one uniform scale, or returns the invalid handle for an empty name.
   Names are inferred. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* Compare four packed words and reduce the mask to a single flag. */
static inline s32 Equal(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    u128 packed = (u128)__builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)mask);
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
void func_00165494(Handle *, const Name *, u128, u128, u128);

Handle *func_00238C80(Handle *out, u128 position, const Name *effect, u128 rotation, f32 scale)
{
    Name name = *effect;
    /* The empty name lives only for the comparison, so the copy below reuses its stack slot. */
    if (({ Name none; name == none; })) {
        out->serial = out->id = -1;
    } else {
        Name copy = name;
        Handle handle;
        func_00165494(&handle, &copy, position, Pack(scale, scale, scale, 0.0f), rotation);
        *out = handle;
    }
    return out;
}
}
