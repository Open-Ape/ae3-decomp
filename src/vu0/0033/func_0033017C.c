/* matching device: use VU0 for the distance comparisons and point adjustment. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline Words SetY(Words value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (Words)__builtin_mips5900_pcpyld(hi, (Double)low);
}

static inline f32 LengthX(Vec v)
{
    f32 x;
    /* matching device: read the low lane of the sum of squares. */
    __asm__("sll %0,%1,0" : "=r"(x) : "0"(v));
    return __builtin_sqrtf(x);
}

/* Layout inferred from the two candidate slots and the point and height loads. */
typedef struct { u8 pad[0x70]; Words point; u8 gap[0x2C]; f32 height; } Target;
typedef struct { u8 pad[0x3C]; Target *targets[2]; } List;
typedef struct { void *pad; List *list; } Group;
typedef struct { u8 pad[0x40]; Group *group; } Owner;
typedef struct { void *pad; Owner *owner; } State;

static inline Vec Position(Target *p)
{
    return (Vec)SetY(p->point, p->height);
}

static inline f32 Distance(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, a);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return LengthX(d);
}

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline Words Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = Pair(x, y);
    Words zw = Pair(z, w);
    return (Words)__builtin_mips5900_ppacw(zw, xy);
}

s32 func_00350988(void);

s32 func_0033017C(State *state, Words point, Vec *out)
{
    s32 mode = func_00350988();
    /* matching device: use t3 for the final result. */
    register s32 found asm("t3") = 0;
    if (mode == 3) {
        Owner *owner = state->owner;
        /* matching device: keep the index in t2 and the initial sentinel in t4. */
        register s32 i asm("t2") = 0;
        register s32 first asm("t4") = -1;
        /* matching device: load the owner before copying the sentinel. */
        asm("" : "+r"(first) : "r"(owner));
        s32 best = first;
        /* matching device: start the group lookup after initializing both indices. */
        asm("" : "+r"(owner) : "r"(i), "r"(best));
        List *list = owner->group->list;
        Target **slot = list->targets;
        do {
            Target *p = *slot;
            if (p && (best < 0 || Distance(Position(p), (Vec)point) <
                                 Distance(Position(list->targets[best]), (Vec)point)))
                best = i;
            ++i;
            /* matching device: advance the slot in the loop branch delay slot. */
            asm("" : "+r"(slot) : "r"(i));
            ++slot;
        } while (i < 2);
        found = 0;

        if (best >= 0) {
            found = 1;
            Vec pos = Position(list->targets[best]);
            Vec up = (Vec)Pack(0, 10.0f, 0, 0);
            *out = __builtin_mips5900_vadd(15, pos, up, pos);
        }
    }
    return found;
}
