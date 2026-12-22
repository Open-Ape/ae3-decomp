/* matching device: -mvu0-use-vf1-vf31 enables the vector math; -fno-sched-interblock keeps both loop increments
   at the bottom of the loop. */
#include "common.h"

/* Recomputes a bounding box from the active items: the largest high corner and the smallest low corner give the
   centre and the half extent. The first active item replaces the zero start values. */
typedef float v4sf __attribute__((vector_size(16)));

struct Item {
    u8 pad0[0x50];
    v4sf high, low;
    s32 id;
};

struct Bounds {
    v4sf center, extent;
    Item **first, **last;
};

static inline v4sf Half(v4sf a)
{
    v4sf o;
    return __builtin_mips5900_vmulf(15, a, 0.5f, o);
}

static inline v4sf Add(v4sf a, v4sf b)
{
    v4sf o;
    return __builtin_mips5900_vadd(15, a, b, o);
}

static inline v4sf Sub(v4sf a, v4sf b)
{
    v4sf o;
    return __builtin_mips5900_vsub(15, a, b, o);
}

static inline v4sf Min(v4sf a, v4sf b)
{
    v4sf o;
    return __builtin_mips5900_vmini(15, a, b, o);
}

static inline v4sf Max(v4sf a, v4sf b)
{
    v4sf o;
    return __builtin_mips5900_vmax(15, a, b, o);
}

extern "C" void func_0027BB98(Bounds *self)
{
    /* matching device: register pins for the two corners and both copies of the begin pointer. */
    register v4sf high asm("vf2"), low asm("vf3");
    u128 lowZero;
    register Item **begin asm("$9");

    u128 highZero = 0;
    /* matching device: keep the two packed zeros as separate values. */
    asm("" : "+r"(highZero));
    Item **last = self->last;
    register Item **first asm("$12") = self->first;
    s32 count = last - first;
    /* matching device: clear the low zero after the count, so it fills the branch delay slot. */
    asm("" : "+r"(count), "=r"(lowZero));
    lowZero = 0;
    if (count != 0) {
        /* matching device: hide the zero from constant propagation. */
        asm("" : "+r"(lowZero));
        begin = first;
        high = (v4sf)highZero;
        low = (v4sf)lowZero;
        s32 found = 0;
        for (u32 i = 0;; i++) {
            if (i >= (u32)(last - begin)) {
                v4sf sum = Add(high, low), size = Sub(high, low);
                self->extent = Half(size);
                self->center = Half(sum);
                break;
            }
            Item *item = begin[i];
            if (item->id >= 0) {
                high = Max(high, item->high);
                low = Min(low, item->low);
                if (!found) {
                    high = item->high;
                    found = 1;
                    low = item->low;
                }
            }
        }
    }
    /* matching device: an empty statement at the shared exit keeps one return, placed before the loop body. */
    asm("");
}
