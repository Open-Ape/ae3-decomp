#include "common.h"
#include "name_compare.h"

/* The stride and the five quadword copies imply an 80-byte entry. */
typedef struct { u128 word[5]; } Entry;
typedef struct { u128 lo, hi; } Key;
typedef struct { Entry *begin, *end; } Range;
typedef struct { u32 pad; Range *range; } Owner;

/* Copies the light settings with the given name to the output and returns 1, or 0 without a match; called by the light
 * objects of a stage. */
s32 LightHolder_find(Owner *owner, const Key *key, Entry *out)
{
    s32 result;
    Key copy;
    u32 i = 0;
    u32 offset = 0;
    copy.lo = key->lo;
    /* matching device: set up both counters between the key loads. */
    asm volatile("" : : "r"(i), "r"(offset));
    copy.hi = key->hi;
    /* matching device: reuse a1 for the local copy. */
    register Key *local asm("a1") = &copy;

    for (;;) {
        Range *range = owner->range;
        Entry *base = range->begin;
        Entry *end = range->end;
        /* matching device: finish the end pointer load before computing the length. */
        asm("" : "+r"(end));
        if (i >= (u32)(end - base)) {
            /* matching device: keep the failure return ahead of the comparison. */
            asm volatile("");
            result = 0;
            break;
        }
        /* matching device: keep the low key in t7 while computing the entry address. */
        register u128 low asm("t7") = local->lo;
        asm("" : "+r"(low));
        Entry *entry = &base[i];
        ++i;
        s32 same = 0;
        if (sameNameAsm4(low, entry->word[0]))
            same = sameNameAsm4(local->hi, entry->word[1]) != 0;
        if ((u8)same) {
            Entry *src = (Entry *)((u8 *)base + offset);
            *out = *src;
            result = 1;
            break;
        }
        offset += sizeof(Entry);
    }
    return result;
}
