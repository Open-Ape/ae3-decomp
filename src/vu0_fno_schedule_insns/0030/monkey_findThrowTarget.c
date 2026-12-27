/* matching device: enable VU0 and disable the first scheduling pass to preserve the loop order. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Inferred from the 8-byte search entries and the position loads. */
typedef struct { u8 pad[0x30]; Words position; } Object;
typedef struct { Object *object; u32 extra; } Entry;
typedef struct { Entry *items; s32 count; u8 status; } List;

void FoundObjects_constructInSphere(List *, Words, f32, Object *, u8);
void EntityHitList_destruct(s32 *);

static inline f32 GetX(Words v)
{
    f32 x;
    /* matching device: move one lane into the scalar path. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Abs(f32 x)
{
    /* matching device: take the absolute value in the same scalar register. */
    asm("abs.s %0,%0" : "+f"(x));
    return x;
}

/* Finds the nearest object at which a monkey can throw its gadget, within the given radius and at most 30 units higher
 * or lower. */
Object *monkey_findThrowTarget(Object *self, f32 radius)
{
    List list;
    Object *best = 0;
    Words pos = self->position;
    FoundObjects_constructInSphere(&list, pos, radius, self, 8);
    /* matching device: test the signed count in t6 before reusing t6 for the cursor. */
    register s32 n asm("t6") = list.count;
    if (n > 0) {
        Vec origin = (Vec)pos;
        f32 limit = 3.4028235e38f;
        /* matching device: keep the loop bound in t3 as the cursor advances. */
        register s32 count asm("t3") = n;
        s32 i = 0;
        Entry *it = list.items;
        /* matching device: use the saved count and the initial cursor together. */
        asm("" : "+r"(count), "+r"(it));
        do {
            Object *obj = it->object;
            Vec p = (Vec)obj->position;
            ++it;
            Vec d = __builtin_mips5900_vsub(15, p, origin, p);
            Vec sum = __builtin_mips5900_vmul(15, d, d, d);
            sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
            f32 y = GetX(__builtin_mips5900_prot3w((Words)d));
            if (!(30.0f < Abs(y))) {
                sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
                f32 dist;
                /* matching device: reuse the sum register for its low word. */
                asm("sll %0,%1,0" : "=r"(dist) : "0"(sum));
                if (dist < limit) {
                    limit = dist;
                    best = obj;
                }
            }
        } while (++i < count);
    }
    EntityHitList_destruct((s32 *)&list);
    return best;
}
