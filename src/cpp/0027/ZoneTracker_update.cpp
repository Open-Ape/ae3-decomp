// Looks up the entry for a packed position whose W is cleared, stores the entry's id in the query and returns the
// entry's result (2 when there is none).
#include "common.h"

typedef long long Pair __attribute__((vector_size(16)));

// A vector address and a lane index, as in the game's element access helpers.
struct LaneRef {
    u128 *vector;
    s32 lane;
    LaneRef(u128 *v, s32 i) : vector(v), lane(i) {}
};

struct Entry {
    u8 pad0[0x74];
    s32 result;
    u8 pad78[0x28];
    s32 id;
};

struct Query {
    s32 id;
    void *owner;
};

/* matching device: typed view of the prototype; the definition takes s32 * and s128 and returns void *. */
extern "C" Entry *SceneZones_findAt(void *, u128, s32);

extern "C" s32 ZoneTracker_update(Query *self, u128 key)
{
    /* matching device: read the key from its argument register. The compiler's own copy of it takes t7, which the
       lane value and the shift amount need. This is the parameter "key" itself, not a separate value. */
    register Pair incoming asm("a1");
    u128 position = key;
    LaneRef w(&position, 3);

    /* The game's lane setter with the value 0. */
    /* matching device: one t7 temporary holds the new lane value and then the shift amount. */
    register s32 temp asm("t7") = 0;
    /* matching device: keep the word mask in t6 through the rotation. */
    register Pair mask asm("t6") = (Pair)(u128)0xFFFFFFFF;
    Pair word;
    /* matching device: only the low 32 bits of the value are defined. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(temp), "r"(mask));
    temp = 16 - w.lane * 4;
    /* matching device: rotate the value and the mask into the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(temp));
    Pair keep = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    u128 flat = (u128)__builtin_mips5900_por(__builtin_mips5900_pand(incoming, keep), word);
    *w.vector = flat;

    Entry *entry = SceneZones_findAt(self->owner, flat, self->id);
    s32 result = 2;
    s32 id = -1;
    if (entry) {
        result = entry->result;
        id = entry->id;
    }
    self->id = id;
    return result;
}
