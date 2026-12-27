#include "common.h"
#include "name_compare.h"

/* The shifted byte count and four output stores imply a 64-byte entry. */
typedef struct { u128 word[4]; } Entry;
typedef struct { u128 lo, hi; } Key;
typedef struct { u8 *begin, *end; } Range;
typedef struct { u32 pad; Range *range; } Owner;

/* Copies the fog settings with the given name to the output and returns 1, or 0 without a match; called by the fog
 * objects of a stage. */
s32 FogParamHolder_find(Owner *owner, const Key *key, Entry *out)
{
    Key copy;
    s32 result;
    u32 i = 0;
    copy.lo = key->lo;
    /* matching device: initialize the index between the two key loads. */
    asm volatile("" : : "r"(i));
    copy.hi = key->hi;
    /* matching device: reuse a1 for the address of the local key. */
    register Key *local asm("a1") = &copy;

    for (;;) {
        /* matching device: reload the range on the back edge in t7. */
        register Range *range asm("t7") = owner->range;
        asm("" : "+r"(range));
        /* matching device: retain the base while reusing the range register for the end. */
        register u8 *base asm("t5") = range->begin;
        register u8 *end asm("t7") = range->end;
        asm("" : "+r"(end));
        if (i >= (u32)((end - base) >> 6)) {
            /* matching device: separate the failure exit from the copy. */
            register s32 missing asm("a1") = 0;
            asm volatile("");
            result = missing;
            break;
        }

        Entry *entry = (Entry *)(base + (i << 6));
        u128 lo = entry->word[0];
        ++i;
        s32 same = 0;
        if (sameName(local->lo, lo))
            same = sameName(local->hi, entry->word[1]) != 0;
        if ((u8)same) {
            out->word[0] = lo;
            /* matching device: set v0 after the first store and before the remaining loads. */
            asm("" : : "m"(out->word[0]));
            register s32 success asm("v0") = 1;
            result = success;
            asm("" : "+r"(result) : : "memory");
            out->word[1] = entry->word[1];
            out->word[2] = entry->word[2];
            out->word[3] = entry->word[3];
            break;
        }
    }
    return result;
}
