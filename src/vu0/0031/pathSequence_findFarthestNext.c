#include "common.h"

/* Inferred from the list walk and the position read at offset 0x20. */
typedef struct {
    u8 pad[0x20];
    s128 position;
} Entry;

typedef struct {
    u8 pad[0x50];
    Entry **entries;
    s32 count;
} List;

typedef float Vec __attribute__((vector_size(16)));

/* matching device: VU0 operations and a low-word transfer keep the sum in registers. */
static inline f32 distanceSquared(s128 position, s128 origin)
{
    Vec d = (Vec)position;
    f32 sum;

    d = __builtin_mips5900_vsub(15, d, (Vec)origin, d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    /* matching device: take the low word of the packed result. */
    __asm__("sll %0,%1,0" : "=r"(sum) : "r"((s128)d));
    return sum;
}

/* Gives the one of the following path sequences whose point is farthest from the given place, or 0 if none follows. */
void *pathSequence_findFarthestNext(void *arg, s128 origin)
{
    List *list = arg;
    s32 limit = 1;
    s32 count = list->count;
    Entry **cursor;
    Entry *best;
    f32 maximum;

    if (count) {
        cursor = list->entries;
        best = *cursor;
        maximum = distanceSquared(best->position, origin);
        if (count > limit) {
            s32 left;
            ++cursor;
            left = count - 1;
            do {
                /* matching device: hold the candidate in t7 through the position load. */
                register Entry *entry asm("t7") = *cursor;
                s128 position = entry->position;
                f32 distance;
                ++cursor;
                distance = distanceSquared(position, origin);
                /* matching device: keep the next load on the loop back edge. */
                __asm__ volatile ("" ::: "memory");
                --left;
                if (maximum < distance) {
                    maximum = distance;
                    best = entry;
                }
            } while (left);
        }
        return best;
    }
    return NULL;
}
