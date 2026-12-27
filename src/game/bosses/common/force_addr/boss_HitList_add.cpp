/* matching device: -fforce-addr keeps the index of the new request separate from the address of the list; the rest of the
 * original file is src/game/bosses/common_*.cpp. */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"

/* matching device: a request as plain quadwords, copied one by one. */
struct RequestBits {
    u128 part[8];
    RequestBits(const RequestBits &r)
    {
        part[0] = r.part[0];
        part[1] = r.part[1];
        part[2] = r.part[2];
        part[3] = r.part[3];
        part[4] = r.part[4];
        part[5] = r.part[5];
        part[6] = r.part[6];
        part[7] = r.part[7];
    }
};

/* Copies a hit into the next place of the list. Nobody checks that there is one left of the eight. */
extern "C" void boss_HitList_add(boss_HitList *self, const boss_HitRequest *request)
{
    RequestBits copy((const RequestBits &)*request);
    RequestBits &out = (RequestBits &)((boss_HitList *)((self->count++ << 7) + (s32)self))->request[0];
    out = copy;
    /* matching device: finish the preceding accesses here. */
    asm volatile("" : : : "memory");
}
