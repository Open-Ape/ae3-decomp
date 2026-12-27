#include "common.h"
#include "name_compare.h"
extern "C" u128 *Placeholder_getLink(s32 a0);
static inline bool IsZero(u128 *v) { return emptyName(v[0]) && emptyName(v[1]); }
/* Counts enemy places with outgoing links before allocating the group list. */
extern "C" void enemy_LinkedPlaceCounter_take(u8 *self, s32 id)
{
    if (!IsZero(Placeholder_getLink(id))) {
        (*(s32 *)(self + 4))++;
    }
}
