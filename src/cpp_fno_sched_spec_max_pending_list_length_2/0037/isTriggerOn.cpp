/* matching device: -fno-sched-spec and --param max-pending-list-length=2
 * keep the upper key store ahead of its packed comparison. */
#include "common.h"
#include "game/entity/parts.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: reduce each four-word equality mask to one flag. */
template <bool separate>
static inline bool AllEqual(v4si mask)
{
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)mask);
    __int128_t wide = (__int128_t)packed;
    u64 bits = wide;
    s32 flag;
    if (separate) {
        /* matching device: keep the upper comparison mask in the branch delay slot. */
        asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=&r"(flag) : "r"(bits));
    } else {
        /* matching device: reuse the lower mask register for its result. */
        asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(bits));
    }
    return flag;
}

struct Key { v4si a, b; };
extern "C" Entity *entities_find(const Key *);
extern "C" s128 D_00719250; /* Whether the trigger of the object with this name is on; false for an empty name, a missing object or one without
 * trigger. */
/* "Trigger" */

extern "C" s32 isTriggerOn(const Key *src)
{
    Key key;
    /* matching device: retain the two key halves across the comparisons. */
    register const Key *copy asm("t7") = src;
    /* matching device: keep the copied key live across the comparison. */
    asm("" : "+r"(copy));
    v4si a = src->a;
    v4si b = copy->b;
    /* matching device: prepare the lookup argument before testing the key. */
    register Key *k asm("a0") = &key;

    key.a = a;
    key.b = b;

    v4si low = __builtin_mips5900_pceqw(a, (v4si)(__int128_t)0);
    /* matching device: hold the upper mask in t6 for the short-circuit test. */
    register v4si high asm("t6");
    /* matching device: schedule this comparison separately from the low half. */
    asm("pceqw %0,%1,$0" : "=r"(high) : "r"(b));
    s32 empty = AllEqual<false>(low) && AllEqual<true>(high);
    /* matching device: reuse t6 after the packed test. */
    register s32 result asm("t6") = 0;
    if (!(empty & 0xff)) {
        Entity *entry = entities_find(k);
        result = 0;
        /* matching device: keep the zero result live at the null check. */
        asm("" : : "r"(result));
        if (entry) {
            TriggerPart *trigger = (TriggerPart *)entry->query(D_00719250);
            result = 0;
            if (trigger)
                result = trigger->on;
        }
    }
    return result;
}
