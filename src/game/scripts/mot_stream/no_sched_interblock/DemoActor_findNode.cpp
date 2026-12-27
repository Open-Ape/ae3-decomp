/* matching device: built without moves of instructions between blocks. */
#include "game/scripts/mot_stream.h"

using simd::Octaword;

typedef s32 Words __attribute__((vector_size(16)));

/* Are all 128 bits the same? */
static inline s32 sameHalf(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    /* matching device: makes one number of the four comparisons. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

extern "C" {

/* The number of the node with this name; 0xFFFF for the actor itself, -1 when there is none. */
s32 DemoActor_findNode(const DemoActor *self, const Octaword *name)
{
    /* matching device: the registers of the comparisons. */
    register u128 low asm("t2") = name->lo;
    register s32 found asm("t7");
    register s32 same asm("t6") = 0;
    u32 index;
    s32 result;
    if (sameHalf(self->place.name.lo, low)) {
        u128 high;
        asm("lq %0,%1" : "=r"(high) : "m"(name->hi));
        asm volatile("");
        register u128 own asm("t7") = self->place.name.hi;
        asm("sltu %0,$0,%1" : "=r"(same) : "r"(sameHalf(own, high)));
    }
    found = same & 0xFF;
    result = NODE_ACTOR;
    index = 0;
    while (!found) {
        register const PoseTrack *first asm("t5") = self->nodes.first;
        if (index >= u32(self->nodes.last - first)) {
            result = NODE_NOT_FOUND;
            asm volatile("" ::: "t7");
            break;
        }
        s32 equal = 0;
        register const PoseTrack *node asm("t6") = first + index;
        asm("" :: "r"(node));
        if (sameHalf(node->name.lo, low))
            equal = sameHalf(node->name.hi, name->hi) != 0;
        result = index;
        found = equal & 0xFF;
        index++;
    }
    return result;
}

}
